// test004.cpp - mail address list handling
//
// Copyright (c) 2026 Kristofer Berggren
// All rights reserved.
//
// nmail is distributed under the MIT license, see LICENSE for details.

#include <clocale>
#include <iostream>
#include <string>

#include "mailutil.h"

#include "unittest.h"

static void TestHasOtherAddrs()
{
  const std::string self = "me@example.com";

  // only own address, with or without name
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("me@example.com", self));
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("My Name <me@example.com>", self));
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("\"Name, My\" <me@example.com>", self));
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("<me@example.com>", self));

  // address compared case insensitively
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("My Name <Me@Example.COM>", self));
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("me@example.com", "ME@example.com"));

  // own address repeated
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("My Name <me@example.com>, me@example.com", self));

  // no addresses
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("", self));
  unittest::ExpectFalse(MailUtil::HasOtherAddrs(" ", self));

  // other address, alone or along with own
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("other@example.com", self));
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("Other <other@example.com>", self));
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("My Name <me@example.com>, Other <other@example.com>", self));
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("Other <other@example.com>, me@example.com", self));
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("\"Name, My\" <me@example.com>, other@example.com", self));

  // similar addresses and own address used as name are other
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("me@example.com.org", self));
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("not.me@example.com", self));
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("me@example.com <other@example.com>", self));

  // group without addresses is other
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("undisclosed-recipients: ; ", self));

  // own address not set
  unittest::ExpectTrue(MailUtil::HasOtherAddrs("me@example.com", ""));
  unittest::ExpectFalse(MailUtil::HasOtherAddrs("", ""));
}

int main()
{
  int rv = 0;

  setlocale(LC_ALL, "");

  try
  {
    TestHasOtherAddrs();
  }
  catch (const std::exception& ex)
  {
    std::cout << "exception: " << ex.what() << std::endl;
    rv = 1;
  }

  return rv;
}
