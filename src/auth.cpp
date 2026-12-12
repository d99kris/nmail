// auth.cpp
//
// Copyright (c) 2021-2026 Kristofer Berggren
// All rights reserved.
//
// nmail is distributed under the MIT license, see LICENSE for details.

#include "auth.h"

#include <cstdlib>
#include <iostream>
#include <string>

#include <sys/time.h>
#include <sys/wait.h>

#include "apputil.h"
#include "cacheutil.h"
#include "config.h"
#include "crypto.h"
#include "fileutil.h"
#include "log.h"
#include "loghelp.h"
#include "oauth2nmailscript.h"
#include "strutil.h"
#include "sysutil.h"

std::mutex Auth::m_Mutex;
std::string Auth::m_Auth;
std::string Auth::m_Pass;
bool Auth::m_AuthEncrypt = false;
bool Auth::m_OAuthEnabled = false;
int64_t Auth::m_ExpiryTime = 0;
std::string Auth::m_CustomClientId;
std::string Auth::m_CustomClientSecret;
std::string Auth::m_LastErrorHint;

bool Auth::InitConfig()
{
  LOG_DEBUG_FUNC(STR());
  static bool inited = [&]()
  {
    const std::map<std::string, std::string> defaultConfig =
    {
      { "oauth2_client_id", "" },
      { "oauth2_client_secret", "" },
    };
    const std::string configPath(AppUtil::GetApplicationDir() + std::string("auth.conf"));
    Config config(configPath, defaultConfig);
    config.LogParamsExcept({ "oauth2_client_id", "oauth2_client_secret" });

    std::lock_guard<std::mutex> lock(m_Mutex);
    m_CustomClientId = config.Get("oauth2_client_id");
    m_CustomClientSecret = config.Get("oauth2_client_secret");
    return true;
  }();
  return inited;
}

void Auth::Init(const std::string& p_Auth, const bool p_AuthEncrypt,
                const std::string& p_Pass, const bool p_IsSetup)
{
  LOG_DEBUG_FUNC(STR(p_Auth, p_AuthEncrypt, "***", p_IsSetup));

  InitConfig();

  std::lock_guard<std::mutex> lock(m_Mutex);
  m_Auth = p_Auth;
  m_AuthEncrypt = p_AuthEncrypt;
  m_Pass = p_Pass;
  m_OAuthEnabled = (m_Auth == "gmail-oauth2") || (m_Auth == "outlook-oauth2");

  if (!m_OAuthEnabled) return;

  InitCacheDir();

  if (!p_IsSetup)
  {
    LoadCache();
  }
  else
  {
    SaveCache(); // perform save in case of unexpected termination
  }
}

void Auth::Cleanup()
{
  LOG_DEBUG_FUNC(STR());

  if (!m_OAuthEnabled) return;

  std::lock_guard<std::mutex> lock(m_Mutex);
  SaveCache();
  FileUtil::RmDir(GetAuthTempDir());
}

bool Auth::ChangePass(const bool p_CacheEncrypt,
                      const std::string& p_OldPass, const std::string& p_NewPass)
{
  if (!p_CacheEncrypt) return true;

  m_AuthEncrypt = p_CacheEncrypt;
  m_Pass = p_OldPass;
  LoadCache();
  m_Pass = p_NewPass;
  SaveCache();

  return true;
}

bool Auth::GenerateToken(const std::string& p_Auth)
{
  LOG_DEBUG_FUNC(STR(p_Auth));

  std::lock_guard<std::mutex> lock(m_Mutex);
  m_Auth = p_Auth;
  FileUtil::RmDir(GetAuthTempDir());
  FileUtil::MkDir(GetAuthTempDir());

  m_OAuthEnabled = (m_Auth == "gmail-oauth2") || (m_Auth == "outlook-oauth2");

  if (!m_OAuthEnabled) return false;

  InitCacheDir();

  int status = PerformAction(Generate);

  return (WIFEXITED(status) && (WEXITSTATUS(status) == 0));
}

std::string Auth::GetName()
{
  std::lock_guard<std::mutex> lock(m_Mutex);
  return GetToken("name");
}

std::string Auth::GetEmail()
{
  std::lock_guard<std::mutex> lock(m_Mutex);
  return GetToken("email");
}

std::string Auth::GetAccessToken()
{
  std::lock_guard<std::mutex> lock(m_Mutex);
  return GetToken("access_token");
}

bool Auth::IsOAuthEnabled()
{
  std::lock_guard<std::mutex> lock(m_Mutex);
  return m_OAuthEnabled;
}

bool Auth::RefreshNeeded()
{
  std::lock_guard<std::mutex> lock(m_Mutex);

  if (!m_OAuthEnabled) return false;

  if (GetTimeToExpirySec() > 0) return false;

  static int64_t lastRefreshNeeded = 0;
  int64_t currentTime = GetCurrentTimeSec();
  static const int64_t minRefreshInterval = 30;

  if (currentTime < (lastRefreshNeeded + minRefreshInterval)) return false;

  lastRefreshNeeded = currentTime;
  return true;
}

bool Auth::RefreshToken()
{
  LOG_DEBUG_FUNC(STR());

  std::lock_guard<std::mutex> lock(m_Mutex);
  if (!m_OAuthEnabled) return false;

  int status = PerformAction(Refresh);

  return (WIFEXITED(status) && (WEXITSTATUS(status) == 0));
}

void Auth::InitCacheDir()
{
  static const int version = 1;
  const std::string cacheDir = GetAuthCacheDir();
  CacheUtil::CommonInitCacheDir(cacheDir, version, m_AuthEncrypt);
}

std::string Auth::GetAuthCacheDir()
{
  return CacheUtil::GetCacheDir() + std::string("auth/");
}

std::string Auth::GetAuthTempDir()
{
  return FileUtil::GetTempDir() + std::string("auth/");
}

void Auth::LoadCache()
{
  FileUtil::RmDir(GetAuthTempDir());
  FileUtil::MkDir(GetAuthTempDir());
  if (m_AuthEncrypt)
  {
    CacheUtil::DecryptCacheDir(m_Pass, GetAuthCacheDir(), GetAuthTempDir());
  }
  else
  {
    FileUtil::CopyFiles(GetAuthCacheDir(), GetAuthTempDir());
  }
}

void Auth::SaveCache()
{
  if (AppUtil::GetReadOnly()) return;

  if (m_AuthEncrypt)
  {
    CacheUtil::EncryptCacheDir(m_Pass, GetAuthTempDir(), GetAuthCacheDir());
  }
  else
  {
    FileUtil::CopyFiles(GetAuthTempDir(), GetAuthCacheDir());
  }
}

std::string Auth::GetTokenStoreTempPath()
{
  return GetAuthTempDir() + m_Auth + std::string(".tokens");
}

std::string Auth::GetClientId()
{
  if (!m_CustomClientId.empty())
  {
    return m_CustomClientId;
  }
  else if (m_Auth == "gmail-oauth2")
  {
    return StrUtil::FromHex("3639393831313539393539322D6338697569646B743963663773347034"
                            "646376726B636A747136687269346F702E617070732E676F6F676C6575"
                            "736572636F6E74656E742E636F6D");
  }
  else if (m_Auth == "outlook-oauth2")
  {
    return StrUtil::FromHex("66373837663138382D643839622D343163342D613939612D3566363963"
                            "61313863313166");
  }
  else
  {
    return "";
  }
}

std::string Auth::GetClientSecret()
{
  if (!m_CustomClientSecret.empty())
  {
    return m_CustomClientSecret;
  }
  else if (m_Auth == "gmail-oauth2")
  {
    return StrUtil::FromHex("6A79664B785F67683536537377486A5952764A4C32564A77");
  }
  else if (m_Auth == "outlook-oauth2")
  {
    return StrUtil::FromHex("59414538517E656747595937344551527436496248757232"
                            "613739554E73676A5669743577634538");
  }
  else
  {
    return "";
  }
}

std::map<std::string, std::string> Auth::GetDefaultTokens()
{
  static const std::map<std::string, std::string> defaultTokens =
  {
    { "access_token", "" },
    { "email", "" },
    { "expires_in", "0" },
    { "ext_expires_in", "0" },
    { "id_token", "" },
    { "name", "" },
    { "refresh_token", "" },
    { "scope", "" },
    { "token_type", "" },
  };
  return defaultTokens;
}

// a missing token store must not be created, as that triggers reauthentication
std::string Auth::GetToken(const std::string& p_Name)
{
  if (!FileUtil::Exists(GetTokenStoreTempPath())) return "";

  Config tokens(GetTokenStoreTempPath(), GetDefaultTokens(), true);
  return tokens.Get(p_Name);
}

int64_t Auth::GetCurrentTimeSec()
{
  struct timeval now;
  gettimeofday(&now, NULL);
  return static_cast<int64_t>(now.tv_sec);
}

void Auth::UpdateExpiryTime()
{
  Config tokens(GetTokenStoreTempPath(), GetDefaultTokens(), true);
  std::string expiresInStr = tokens.Get("expires_in");
  static const int64_t marginTime = 60; // renew slightly before expiry
  int64_t expiresIn = strtoll(expiresInStr.c_str(), NULL, 10) - marginTime;
  m_ExpiryTime = GetCurrentTimeSec() + expiresIn;
  LOG_DEBUG("oauth2 expires in %lld sec", (long long)expiresIn);
}

// log non-sensitive token store metadata to help diagnose login failures;
// fingerprints are short sha256 prefixes for correlating entries, not secrets
void Auth::LogTokenStoreMetadata()
{
  Config tokens(GetTokenStoreTempPath(), GetDefaultTokens(), true);
  const std::string accessToken = tokens.Get("access_token");
  const std::string refreshToken = tokens.Get("refresh_token");
  const std::string accessFp = accessToken.empty() ? "empty" : Crypto::SHA256(accessToken).substr(0, 8);
  const std::string refreshFp = refreshToken.empty() ? "empty" : Crypto::SHA256(refreshToken).substr(0, 8);
  LOG_DEBUG("oauth2 store: access_token fp=%s len=%d refresh_token fp=%s len=%d "
            "token_type=%s expires_in=%s ext_expires_in=%s scope=\"%s\"",
            accessFp.c_str(), (int)accessToken.size(),
            refreshFp.c_str(), (int)refreshToken.size(),
            tokens.Get("token_type").c_str(),
            tokens.Get("expires_in").c_str(),
            tokens.Get("ext_expires_in").c_str(),
            tokens.Get("scope").c_str());
}

// extract the single-line "hint: " reason emitted by oauth2nmail, if any, so the
// ui can tell the user what went wrong without them having to inspect log.txt
void Auth::UpdateLastErrorHint(const std::string& p_Output)
{
  m_LastErrorHint.clear();

  static const std::string prefix = "hint: ";
  size_t pos = p_Output.find(prefix);
  if (pos == std::string::npos) return;

  if ((pos != 0) && (p_Output[pos - 1] != '\n')) return;

  pos += prefix.size();
  const size_t end = p_Output.find('\n', pos);
  m_LastErrorHint = p_Output.substr(pos, (end == std::string::npos) ? end : (end - pos));
}

std::string Auth::GetLastErrorHint()
{
  std::lock_guard<std::mutex> lock(m_Mutex);
  return m_LastErrorHint;
}

int64_t Auth::GetTimeToExpirySec()
{
  return (m_ExpiryTime - GetCurrentTimeSec());
}

bool Auth::HasExpiryTime()
{
  return (m_ExpiryTime != 0);
}

int Auth::PerformAction(const AuthAction p_AuthAction)
{
  static const std::string type = m_Auth;
  static const std::string clientId = GetClientId();
  static const std::string clientSecret = GetClientSecret();
  static const std::string tokenStore = GetTokenStoreTempPath();

  // Use the bundled oauth2nmail helper, extracted to the temp dir and invoked
  // via python3 (no exec bit needed, portable across Linux/macOS/Termux).
  const std::string scriptPath =
    SysUtil::ExtractEmbeddedScript("oauth2nmail", Oauth2nmailScript, sizeof(Oauth2nmailScript));

  setenv("OAUTH2_TYPE", type.c_str(), 1);
  setenv("OAUTH2_CLIENT_ID", clientId.c_str(), 1);
  setenv("OAUTH2_CLIENT_SECRET", clientSecret.c_str(), 1);
  setenv("OAUTH2_TOKEN_STORE", tokenStore.c_str(), 1);

  std::string outPath = FileUtil::GetTempFilename(".txt");
  std::string command =
    "python3 '" + scriptPath + "' " + ((p_AuthAction == Generate) ? "-g" : "-r") +
    " > " + outPath + " 2>&1";

  struct timeval actionStart;
  gettimeofday(&actionStart, NULL);
  int status = SysUtil::System(command);
  struct timeval actionEnd;
  gettimeofday(&actionEnd, NULL);
  const long long actionDurMs = ((actionEnd.tv_sec - actionStart.tv_sec) * 1000LL) +
    ((actionEnd.tv_usec - actionStart.tv_usec) / 1000LL);
  const std::string output = FileUtil::ReadFile(outPath);
  UpdateLastErrorHint(output);
  if (WIFEXITED(status) && (WEXITSTATUS(status) == 0))
  {
    LOG_DEBUG((p_AuthAction == Generate) ? "oauth2 generate ok (%lld ms)"
                                         : "oauth2 refresh ok (%lld ms)", actionDurMs);
    UpdateExpiryTime();
    LogTokenStoreMetadata();
    if (!output.empty())
    {
      LOG_DEBUG("%s", output.c_str());
    }
  }
  else if (WIFEXITED(status))
  {
    LOG_WARNING((p_AuthAction == Generate) ? "oauth2 generate failed (%d, %lld ms): %s"
                                           : "oauth2 refresh failed (%d, %lld ms): %s",
                WEXITSTATUS(status), actionDurMs, command.c_str());
    std::cerr << output;
    if (!output.empty())
    {
      LOG_WARNING("%s", output.c_str());
    }

    if (WEXITSTATUS(status) == 7)
    {
      std::string msg = "try setup: nmail -d " + AppUtil::GetApplicationDir() + " -s " + m_Auth;
      LOG_WARNING("%s", msg.c_str());
    }
  }
  else if (WIFSIGNALED(status))
  {
    LOG_WARNING((p_AuthAction == Generate) ? "oauth2 generate killed (%d, %lld ms)"
                                           : "oauth2 refresh killed (%d, %lld ms)",
                WTERMSIG(status), actionDurMs);
    std::cerr << output;
    if (!output.empty())
    {
      LOG_WARNING("%s", output.c_str());
    }
  }
  else if (WIFSTOPPED(status))
  {
    LOG_WARNING((p_AuthAction == Generate) ? "oauth2 generate stopped %d"
                                           : "oauth2 refresh stopped %d",
                WSTOPSIG(status));
    std::cerr << output;
  }
  else if (WIFCONTINUED(status))
  {
    LOG_WARNING((p_AuthAction == Generate) ? "oauth2 generate continued"
                                           : "oauth2 refresh continued");
    std::cerr << output;
  }

  FileUtil::DeleteFile(outPath);

  return status;
}
