Custom OAuth 2.0 Application for Gmail
======================================

nmail's own OAuth 2.0 application is not verified by Google, which limits it
to invited users and to logins lasting seven days, after which nmail opens the
web browser to log in again. Registering your own application with Google
avoids both limitations. It is free, and takes a few minutes.

This guide covers Gmail only. For other alternatives, see
[Gmail Setup](/README.md#gmail-setup).

Register Application
--------------------

Google offers two ways to register an application for own use. Use `Personal`
if it is offered for your account, otherwise `External`.

### Personal

A personal application can only be used with the Google account that created
it. It needs no verification, and does not show any warning during login.

1. Log in to the Google account to be used with nmail, and open
   [Quick setup for personal use](https://console.cloud.google.com/auth/overview/personal).
2. Select or create a project.
3. Select application type `Desktop app`, accept the terms and continue.
4. Copy the client id and client secret. The secret is only shown once.

### External

An external application can be used with up to 100 Google accounts, which
suits a few accounts of your own.

1. Open [Google Auth Platform](https://console.cloud.google.com/auth/overview)
   and select or create a project.
2. Click `Get started`, enter an app name (e.g. `nmail`) and your email
   address, select audience `External`, and complete the steps.
3. Under `Clients`, create a client with application type `Desktop app`.
4. Copy the client id and client secret. The secret is only shown once.
5. Under `Audience`, click `Publish app`, so that publishing status changes
   from `Testing` to `In production`.

Step 5 is important, as logins expire after seven days for applications in
`Testing`. Once published, Google suggests verifying the application, which is
not needed for own use. Should `Publish app` not be available, Google may
first require a home page and privacy policy link under `Branding`.

Configure nmail
---------------

Enter the client id and client secret in `~/.config/nmail/auth.conf` (create
the directory and file if they do not exist):

    oauth2_client_id=1234567890-abcdefghijklmnop.apps.googleusercontent.com
    oauth2_client_secret=ABCDEF-abcdefghijklmnopqrstuvwxyz

For a new account, then run `nmail -s` and select OAuth2 as auth method. For
an account already set up with OAuth 2.0, instead delete the access tokens,
and start nmail to log in again:

    rm ~/.config/nmail/cache/auth/gmail-oauth2.tokens

Log In
------

For an external application, Google shows the warning `Google hasn't verified
this app` during login. Click `Advanced`, then `Go to nmail (unsafe)`. The
application is your own, so this is expected.

If the consent screen lists permissions with checkboxes, ensure access to
Gmail is checked, as nmail cannot log in to the mail server without it.

Good to Know
------------

Google may still end a login, upon which nmail opens the web browser to log in
again, when:

- nmail has not been used with the account for six months
- the Google account password is changed
- access is removed under
  [Third-party apps & services](https://myaccount.google.com/connections)

Google also deletes applications not used for six months, after a warning by
email. In that case register a new application.
