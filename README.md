nmail
=====

| **Linux** | **Mac** |
|-----------|---------|
| [![Linux](https://github.com/d99kris/nmail/workflows/Linux/badge.svg)](https://github.com/d99kris/nmail/actions?query=workflow%3ALinux) | [![macOS](https://github.com/d99kris/nmail/workflows/macOS/badge.svg)](https://github.com/d99kris/nmail/actions?query=workflow%3AmacOS) |

nmail is a terminal-based email client for Linux and macOS with a user
interface similar to Alpine.

<p align="center">
  <img alt="screenshot nmail" src="doc/screenshot-nmail.png" width="738"><br>
  <sub>nmail with the pastel-blue theme, see <a href="https://github.com/d99kris/nmail/wiki/Themes">Themes</a> for more.</sub>
</p>

Features
--------
- View HTML formatted emails as Markdown
- Compose HTML emails using Markdown formatting
- Send and receive email over IMAP and SMTP
- Open and view attachments in external program
- Search emails in local cache and on server
- Save and continue editing draft messages
- Compose and queue emails for sending while offline
- Setup wizard with settings for common email providers
- Auto-generated address book from email messages
- Local cache using SQLite (optionally encrypted)
- Multi-threaded email fetch and send in background
- Compose using built-in or external editor
- View using built-in or external viewer
- Append customizable signature to emails
- User interface similar to Alpine
- Customizable themes and key bindings

Not Supported / Out of Scope
----------------------------
- Local mailbox downloaded by third-party application (OfflineIMAP, fdm, etc)
- Multiple email accounts in a single session
- Special handling for Gmail labels
- Threaded view


Quick Install
=============
Pre-built binary for Linux and macOS:

    curl -fsSL https://raw.githubusercontent.com/d99kris/nmail/master/utils/install.sh | bash

For other installation options, see the sections below.


Usage
=====

Usage:

    nmail [OPTION]

Command-line Options:

    -c, --cache-encrypt
        prompt for cache encryption during oauth2 setup

    -d, --confdir <DIR>
        use a different directory than ~/.config/nmail

    -e, --verbose
        enable verbose logging

    -ee, --extra-verbose
        enable extra verbose logging

    -h, --help
        display this help and exit

    -k, --keydump
        key code dump mode

    -o, --offline
        run in offline mode

    -p, --pass
        change password

    -ro, --read-only
        run shadow instance with read-only cache access

    -s, --setup [SERVICE]
        setup wizard, detects service from email address if not specified

    -t, --theme [THEME]
        install color theme, or select from list of available themes if not
        specified

    -v, --version
        output version information and exit

    -x, --export <DIR>
        export cache to specified dir in Maildir format

Configuration files:

    ~/.config/nmail/auth.conf
        configures custom oauth2 client id and secret

    ~/.config/nmail/key.conf
        configures user interface key bindings

    ~/.config/nmail/main.conf
        configures mail account and general settings

    ~/.config/nmail/ui.conf
        customizes user interface settings

Examples:

    nmail -s
        setup nmail for an email account


Supported Platforms
===================

nmail is developed and tested on Linux and macOS. The current version has been
tested on:

- macOS Sequoia 15.8
- Ubuntu 26.04 LTS


Install using Package Manager
=============================

macOS
-----
**Brew**

    brew install nmail

**MacPorts**

    sudo port install nmail

Linux
-----
**Arch**

There are three AUR packages available -
[nmail](https://aur.archlinux.org/packages/nmail) (stable release),
[nmail-git](https://aur.archlinux.org/packages/nmail-git) (latest git) and
[nmail-bin](https://aur.archlinux.org/packages/nmail-bin) (prebuilt binary).

    git clone https://aur.archlinux.org/nmail.git && cd nmail
    makepkg -srciA

**Guix**

    guix install nmail


Install Pre-built Binary
========================
Supported on Linux (glibc >= 2.28 or musl) x86_64 and arm64, as well as macOS
arm64.

**Install**

    curl -fsSL https://raw.githubusercontent.com/d99kris/nmail/master/utils/install.sh | bash

**Upgrade**

    nmail -u

Upgrades to the latest release, or to specified version: `nmail -u 5.16.4`.

**Uninstall**

    curl -fsSL https://raw.githubusercontent.com/d99kris/nmail/master/utils/uninstall.sh | bash

**Install Location**

Installs to `~/.local/{bin,share}`. Override via the `NMAIL_PREFIX` environment
variable, e.g.:

    export NMAIL_PREFIX=/usr/local


Build from Source
=================
**Get Source**

    git clone https://github.com/d99kris/nmail && cd nmail

Using make.sh script
--------------------
If using macOS, Alpine, Arch, Fedora, Gentoo, Raspbian or Ubuntu, one can use
the `make.sh` script provided.

**Dependencies**

    ./make.sh deps

**Build / Install**

    ./make.sh build && ./make.sh install

**Install Location**

Installs to a system prefix such as `/usr/local`. Override via the
`NMAIL_PREFIX` environment variable (a user-writable prefix installs without
sudo/doas), e.g.:

    export NMAIL_PREFIX=~/.local

Manually
--------
**Dependencies**

macOS

    brew install openssl ncurses xapian sqlite libmagic ossp-uuid

Arch

    sudo pacman -Sy cmake make openssl ncurses xapian-core sqlite cyrus-sasl zlib file

Debian-based (Ubuntu, Raspbian, etc)

    sudo apt install git cmake build-essential libssl-dev libreadline-dev libncurses5-dev libxapian-dev libsqlite3-dev libsasl2-dev libsasl2-modules zlib1g-dev libmagic-dev uuid-dev

Fedora

    sudo yum -y install cmake openssl-devel ncurses-devel xapian-core-devel sqlite-devel cyrus-sasl-devel cyrus-sasl-plain zlib-devel file-devel libuuid-devel clang

Gentoo

    sudo emerge -n dev-util/cmake dev-libs/openssl sys-libs/ncurses dev-libs/xapian dev-db/sqlite dev-libs/cyrus-sasl sys-libs/zlib sys-apps/file

**Build**

    mkdir -p build && cd build && cmake .. && make -s

**Install**

    sudo make install


Getting Started
===============

Setup Wizard
------------
Use the setup wizard to set up nmail for the account. It detects the email
service from the email address, and prompts for server details if the service
is not known. Example (replace example@gmail.com with your actual email
address):

    $ nmail -s
    Starting setup wizard (ctrl-c to cancel)

    Email:         example@gmail.com
    Name:          Firstname Lastname
    Provider:      Gmail

    Auth method
    1. Password    (requires app password)
    2. OAuth2      (requires invite)
    Select:        1

    App password can be created at https://myaccount.google.com/apppasswords

    Password:

    Save password: y

    Config saved to ~/.config/nmail/main.conf

Running nmail without a config file also starts the setup wizard.

If the service is not detected, e.g. for a custom domain behind a spam filter,
it may be specified explicitly, e.g. `nmail -s outlook`. Refer to
[providers](https://github.com/d99kris/nmail/tree/master/providers) for
supported services.

Special folders (drafts, sent, spam and trash) not configured are detected at
first login, and saved in `~/.config/nmail/main.conf`.

Gmail Setup
-----------
Gmail requires either an app password, or OAuth 2.0 access. Refer to
[Gmail Prerequisites](#gmail-prerequisites) for enabling IMAP access and
password authentication, and [OAuth 2.0](/doc/OAUTH2.md) for OAuth 2.0
authentication.

iCloud Setup
------------
iCloud requires setting up an app-specific password under
[Apple Account](https://account.apple.com). Select `App-Specific Passwords`
and then click `+` and set a name, e.g. `IMAP`, and click `Create`.
Use the generated password with nmail.

Outlook (and Hotmail) Setup
---------------------------
Microsoft has disabled password authentication for most accounts, so the setup
wizard defaults to OAuth 2.0 for Outlook. Refer to [OAuth 2.0](/doc/OAUTH2.md)
for details.

Other Email Providers
---------------------
For email services not known by the setup wizard, it prompts for IMAP and SMTP
server details. Alternatively nmail can be configured manually, by creating
the config file `~/.config/nmail/main.conf` in your favourite text editor with
the required fields:

    address=example@example.com
    drafts=Drafts
    imap_host=imap.example.com
    imap_port=993
    inbox=Inbox
    name=Firstname Lastname
    sent=Sent
    smtp_host=smtp.example.com
    smtp_port=587
    spam=Spam
    trash=Trash
    user=example@example.com

The folder fields (drafts, sent, spam and trash) may be left empty, to be
detected at first login.

Full example of a config file `~/.config/nmail/main.conf`:

    address=example@example.com
    addressbook_encrypt=0
    assert_abort=0
    auth=pass
    auth_encrypt=1
    browser_cmd=
    cache_encrypt=0
    cache_index_encrypt=0
    client_store_sent=0
    copy_to_trash=0
    coredump_enabled=0
    downloads_dir=
    drafts=Drafts
    editor_cmd=
    file_picker_cmd=
    folders_exclude=
    html_preview_cmd=
    html_to_text_cmd=
    html_viewer_cmd=
    idle_delay_sec=15
    idle_inbox=1
    idle_timeout_min=29
    imap_host=imap.example.com
    imap_port=993
    inbox=Inbox
    link_open_cmd=
    logdump_enabled=0
    msg_viewer_cmd=
    name=Firstname Lastname
    network_timeout_sec=30
    pager_cmd=
    parts_viewer_cmd=
    prefetch_all_headers=1
    prefetch_level=2
    queue_encrypt=1
    save_pass=1
    send_ip=1
    sent=Sent
    server_timestamps=0
    smtp_host=smtp.example.com
    smtp_port=587
    smtp_user=
    sni_enabled=1
    spam=Spam
    text_to_html_cmd=
    trash=Trash
    user=example@example.com
    verbose_logging=0
    version_used=

### address

The from-address to use. Required for sending emails.

### addressbook_encrypt

Indicates whether nmail shall encrypt local address book cache or not. Enabling
it has some performance impact when starting and exiting nmail (default
disabled).

### assert_abort

Specifies whether to abort execution (crash) if assertions fail.
Primarily intended for debugging.

### auth

Specifies whether nmail shall use password authentication (`pass`) or OAuth 2.0
authentication (`gmail-oauth2` or `outlook-oauth2`). Refer to
[OAuth 2.0](/doc/OAUTH2.md) for details.

### auth_encrypt

Indicates whether nmail shall encrypt local OAuth 2.0 access token store
(default enabled). Refer to [OAuth 2.0](/doc/OAUTH2.md#token-encryption)
for details.

### browser_cmd

Allows overriding environment variable `$BROWSER` which controls the default
web browser to use, for example for OAuth login. Refer to
[OAuth 2.0](/doc/OAUTH2.md#web-browser) for details.

### cache_encrypt

Indicates whether nmail shall encrypt local message cache or not. Enabling
it has some performance impact when starting and exiting nmail, as well as
when navigating to different folders (default disabled).

### cache_index_encrypt

Indicates whether nmail shall encrypt local search index or not. Enabling
it has some performance impact when starting and exiting nmail (default
disabled).

### client_store_sent

This field should generally be left `0`. It indicates whether nmail shall
upload sent emails to configured `sent` folder. Many email service
providers (Gmail, Outlook, etc.) do this on server side, so this should
only be enabled if emails sent using nmail do not automatically get stored
in the sent folder.

### copy_to_trash

Specifies whether to delete messages by copying them to trash and then deleting
from current folder, instead of using the IMAP move command. This was added to
provide a workaround for a
[Gmail IMAP server issue](https://github.com/d99kris/nmail/issues/172) which
has since been fixed. The setting is now disabled by default.

### coredump_enabled

Specifies whether to enable core dumps on application crash.

### downloads_dir

Specifies a custom downloads directory path to save attachments to, for example
`downloads_dir=~/Downloads`. If not specified, the current working dir is used.

### drafts

Name of drafts folder - needed if using functionality to postpone email
editing. Detected at first login if not specified.

### editor_cmd

The field `editor_cmd` allows overriding which external editor to use when
composing / editing an email using an external editor (`Ctrl-E`). If not
specified, nmail will use the editor specified by the environment variable
`$EDITOR`. If `$EDITOR` is not set, nmail will use `nano`. See
[External command arguments](#external-command-arguments).

### file_picker_cmd

By default when using `Ctrl-T` to select attachment files, the nmail internal
file picker is used. By specifying this parameter an external command may be
used instead. The command must output selected file(s) separated by line
breaks, on stdout. Examples:

nnn: `file_picker_cmd=TMP=$(mktemp); 2>&1 nnn -p ${TMP}; (cat ${TMP} | tr '\0' '\n' | uniq; rm ${TMP})`

ranger: `file_picker_cmd=TMP=$(mktemp); 2>&1 ranger --choosefiles=${TMP}; (cat ${TMP}; rm ${TMP})`

### folders_exclude

This field allows excluding certain folders from being accessible in nmail
and also from being indexed by the search engine. This is mainly useful for
email service providers with "virtual" folders that are holding copies of
emails in other folders. When using the setup wizard to configure a Gmail
account, this field will be configured to
`"[Gmail]/All Mail","[Gmail]/Important","[Gmail]/Starred"`. As an alternative
to configuring this parameter for Gmail, folders can be excluded from IMAP
access on server side. In Gmail web interface, navigate to "Settings",
"See all settings", "Labels" and untick "Show in IMAP" for "Starred",
"Important" and "All Mail".

### html_preview_cmd

This field allows overriding the external viewer used when previewing
messages composed using markdown. The viewer may be a terminal-based
program, e.g. `w3m -o confirm_qq=false '%1'`. By default nmail uses
`open '%1'` on macOS and `xdg-open '%1' >/dev/null 2>&1` on Linux. See
[External command arguments](#external-command-arguments).

### html_to_text_cmd

This field allows customizing how nmail should convert HTML emails to text.
If not specified, nmail uses its built-in converter
[nhtmlmd](/ext/nhtmlmd), which renders HTML emails as markdown text (bold,
italic, headings, lists, quotes and tables, with links shown as their text).
An external command may be used instead, for example:
- `pandoc -f html -t plain+literate_haskell --wrap=preserve`
- `w3m -T text/html -I utf-8 -dump`
- `lynx -assume_charset=utf-8 -display_charset=utf-8 -nomargins -dump`
- `elinks -dump-charset utf-8 -dump`

The command receives the HTML file path as its final argument, see
[External command arguments](#external-command-arguments).

### html_viewer_cmd

This field allows overriding the external viewer used when viewing message
html using `V`. If not specified, nmail checks if `w3m`, `lynx` or `elinks`
is available on the system (in that order), with fallback to
`xdg-open` (Linux) and `open` (macOS). The exact default commands used:
- `LESSOPEN="|$(which lesspipe.sh lesspipe | head -1) %s" w3m -o confirm_qq=0 -o use_mouse=0 -o use_lessopen=1 '%1'`
- `lynx '%1'`
- `elinks '%1'`
- `xdg-open '%1' >/dev/null 2>&1` or `open '%1'`

See [External command arguments](#external-command-arguments).

Refer to [Tips](/doc/TIPS.md) for viewing attachments such as PDF in the
terminal.

### idle_delay_sec

This parameter controls the delay in seconds (default 15) after the last
network operation before nmail enters imap idle.

### idle_inbox

This parameter controls whether imap idle should watch the inbox for new
messages (default enabled) or the currently selected imap folder.

### idle_timeout_min

This parameter controls the imap idle timeout in minutes (default 29). This
should generally not be changed, refer to RFC 2177 for details.

### imap_host

IMAP hostname / address. Required for fetching emails.

### imap_port

IMAP port. Required for fetching emails.

### inbox

IMAP inbox folder name. Required for nmail to open the proper default folder.

### link_open_cmd

This field allows overriding the command used for opening links selected in
message view, see `markdown_view_links` and `plain_view_links` (not used for
`mailto:` links). By default nmail uses `open '%1'` on macOS and
`xdg-open '%1' >/dev/null 2>&1` on Linux. See
[External command arguments](#external-command-arguments).

### logdump_enabled

Specifies whether to dump warning and error log messages to stdout upon exit.

### msg_viewer_cmd

This field allows overriding the command used for externally viewing a
message (`.eml` file) with `W`. By default nmail uses `open '%1'` on macOS
and `xdg-open '%1' >/dev/null 2>&1` on Linux. See
[External command arguments](#external-command-arguments).

### name

Real name of sender. Recommended when sending emails.

### network_timeout_sec

Specify timeout for IMAP and SMTP operations in seconds. If using a very slow
network connection and sending very large emails it may be necessary to
increase this timeout. By setting it to 0 network operations will not time
out. Default 30 seconds.

### pager_cmd

The field `pager_cmd` allows overriding which external pager / text viewer to
use when viewing an email using an external pager (`E`). If not specified,
nmail will use the pager specified by the environment variable `$PAGER`.
If `$PAGER` is not set, nmail will use `less`. See
[External command arguments](#external-command-arguments).

### parts_viewer_cmd

This field allows overriding the external viewer used when viewing email
parts and attachments. By default nmail uses `open '%1'` on macOS and
`xdg-open '%1' >/dev/null 2>&1` on Linux. See
[External command arguments](#external-command-arguments).

### prefetch_all_headers

Determines whether nmail shall fetch headers for all messages when viewing a
folder, or only the latest based on message uid. By disabling this option there
is no guarantee folder message lists are sorted by timestamp, as only headers
for the last messages stored/added in the folder will be retrieved from server.
Also note that some other nmail features may operate in degraded mode when this
setting is disabled. The ability to disable pre-fetching of all headers is
mainly to encompass use-cases where one wants to minimize network usage, or
use nmail without persistent cache. Default enabled.

### prefetch_level

Messages are pre-fetched from server based on the `prefetch_level` config
setting. The following levels are supported:

    0 = no pre-fetching, messages are retrieved when viewed
    1 = pre-fetching of currently selected message
    2 = pre-fetching of all messages in current folder view (default)
    3 = pre-fetching of all messages in all folders, i.e. full sync

With level 0-2 configured, pre-fetch level 3 - a single full sync - may be
triggered at run-time by pressing `s` from the message list.

### queue_encrypt

Indicates whether nmail shall encrypt local message offline queue or not
(default enabled).

### save_pass

Specifies whether nmail shall store the password(s) (default enabled).

### send_ip

Controls whether to send client local IP address (otherwise local hostname) in
SMTP handshaking when sending outgoing emails (default enabled).

### sent

IMAP sent folder name. Used by nmail if `client_store_sent` is enabled to store
copies of outgoing emails. Detected at first login if not specified.

### server_timestamps

Use server timestamps for messages, rather than the timestamp in the message
header (default disabled).

### smtp_host

SMTP hostname / address. Required for sending emails.

### smtp_port

SMTP port. Required for sending emails. Default 587.

### smtp_user

The field `smtp_user` should generally be left blank, and only be specified in
case the email account has different username and password for sending emails
(or if one wants to use one email service provider for receiving and another
for sending emails). If not specified, the configured `user` field will be
used.

### sni_enabled

Controls whether to enable Server Name Indication (SNI) during TLS handshaking.

### spam

IMAP spam folder name. Optional. When set, deleting messages from the spam
folder removes them permanently (same as deleting from `trash`), rather than
moving them to `trash`. Detected at first login if not specified.

### spell_cmd

This field specifies a custom command to use for spell checking composed
messages. If not specified, nmail checks if `aspell` or `ispell` is available
on the system (in that order), and uses the first found. The command used is
one of:
- `aspell -c`
- `ispell -o -x`

### text_to_html_cmd

This field allows customizing how nmail should convert composed plain text
markdown message to corresponding text/html part. If not specified, nmail
uses its built-in converter [nhtmlmd](/ext/nhtmlmd) (GitHub flavored
markdown, with line breaks preserved). An external command may be used
instead, for example:
- `pandoc -s -f gfm -t html`
- `markdown`

The command receives the markdown file path as its final argument.

### trash

IMAP trash folder name. Needs to be specified in order to delete emails.
Detected at first login if not specified.

### user

Email account username for IMAP (and SMTP).

### verbose_logging

Allows forcing nmail to enable specified logging level:

    0 = info, warnings, errors (default)
    1 = debug (same as `-e`, `--verbose` - enable verbose logging)
    2 = trace (same as `-ee`, `--extra-verbose` - enable extra verbose logging)

### version_used

For internal use only. Stores version used for last successful execution. May
be used for debugging startup crash / hang regressions.

### External command arguments

The fields `editor_cmd`, `html_preview_cmd`, `html_to_text_cmd`,
`html_viewer_cmd`, `link_open_cmd`, `msg_viewer_cmd`, `pager_cmd`,
`parts_viewer_cmd`, `spell_cmd` and `text_to_html_cmd` specify commands which
nmail calls with a file path (or link) argument. The placeholder `%1` in the
command is replaced with the argument, single-quoted and escaped by nmail,
for example `parts_viewer_cmd=xdg-open '%1' >/dev/null 2>&1`. If the command
does not contain `%1`, the argument is added at the end of the command.


Multiple Email Accounts
=======================

nmail does not currently support multiple email accounts (in a single session).
It is however possible to run multiple nmail instances in parallel with
different config directories (and thus different email accounts), but it will
be just that - multiple instances - each in its own terminal. To facilitate
such usage one can set up aliases for accessing different accounts, e.g.:

    alias gm='nmail -d ${HOME}/.config/nmail-gm' # gmail
    alias hm='nmail -d ${HOME}/.config/nmail-hm' # hotmail


Email Viewer
============

The email navigator / viewer supports the following commands:

    <              select folder
    >              view message / attachments
    p              previous message
    n              next message
    r              reply all
    R              reply to sender
    f              forward
    F              forward as attachment
    d              delete
    c              compose
    C              compose copy of message
    l              refresh current folder
    m              move with auto-selection of folder
    M              move with manual selection of folder
    t              toggle unread
    v              view html part in external viewer
    x              export
    z              import
    w              view message in external viewer
    i              goto inbox
    a              select all
    /              search
    '              search server
    <space>        select
    s              start full sync
    s              save message as plain text (in message view)
    S              save message as markdown (in message view, html emails)
    =              search messages with same subject
    -              search messages with same sender
    j              jump to message in search results

    !              sort by unread flag
    @              sort by attachment flag
    #              sort by date
    $              sort by sender name
    %              sort by subject

    1              filter by current message unread flag
    2              filter by current message attachment flag
    3              filter by current message date
    4              filter by current message sender name
    5              filter by current message subject

    `              filter reset


Attachments Viewer
==================

The attachments / parts viewer supports the following commands:

    <              view message
    >              view part
    p              previous part
    n              next part
    s              save selected part
    a              save all named parts
    v              view part in external html viewer
    i              goto inbox
    q              quit


Compose Editor
==============

The built-in email compose editor in nmail supports the following:

    Alt-Backspace  delete previous word
    Alt-Delete     delete next word
    Alt-Left       move the cursor backward one word
    Alt-Right      move the cursor forward one word
    Arrow keys     move the cursor
    Backspace      backspace
    Ctrl-C         cancel message
    Ctrl-E         edit message in external editor
    Ctrl-K         delete current line
    Ctrl-N         toggle markdown editing
    Ctrl-O         postpone message
    Ctrl-R         toggle rich headers (bcc)
    Ctrl-T         to select, from address book / from file dialog
    Ctrl-V         preview html part (using markdown to html conversion)
    Ctrl-X         send message
    Delete         delete
    Enter          new line
    Esc <key>      alternative to Alt-<key>
    Page Up/Down   move the cursor page up / down

The email headers `To`, `Cc` and `Attchmnt` support comma-separated values, ex:

    To      : Alice <alice@example.com>, Bob <bob@example.com>
    Cc      : Chuck <chuck@example.com>, Dave <dave@example.com>
    Attchmnt: localpath.txt, /tmp/absolutepath.txt
    Subject : Hello world

Attachment paths may be local (just filename) or absolute (full path).


Email Search
============

Local Search
------------
Press `/` in the message list view to search the local cache for an email. The
local cache can be fully synchronized with server by pressing `s`. The search
engine supports queries with `"quoted strings"`, `+musthave`, `-mustnothave`,
`partialstring*`, `AND`, `OR`, `XOR` and `NOT`.

Search terms may be prefixed by `body:`, `subject:`, `from:`, `to:` or
`folder:` to search only specified fields. By default search query terms are
combined with `AND` unless specified. Results are sorted by email timestamp.

Server Search
-------------
Press `'` in the message list view to search the server for emails in the
current active folder. The server search supports space-separated terms which
may be prefixed by `body:`, `subject:`, `from:` or `to:`. The search query
terms are implicitly combined with logical "and". Results are sorted by email
timestamp.

Exit Search
-----------
Press `<` or `Left` to exit search results and go back to current folder
message list.


Troubleshooting
===============

Refer to [Debugging](/doc/DEBUGGING.md) for details.


User Discussion Forums
======================

Telegram Group
--------------
A Telegram group [https://t.me/nmailusers](https://t.me/nmailusers) is
available for users to discuss nmail usage and related topics.


Security
========

nmail caches data locally to improve performance. Cached data can be encrypted
by setting `cache_encrypt=1` in main.conf. Message databases are
then encrypted using OpenSSL AES256-CBC with a key derived from a random salt
and the email account password. Folder names are hashed using SHA256 (thus not
encrypted).

Storing the account password (`save_pass=1` in main.conf) is *not* secure.
While nmail encrypts the password, the key is trivial to determine from
the source code. Only store the password if measures are taken to ensure
`~/.config/nmail/secret.conf` cannot be accessed by a third-party.


Configuration
=============

Aside from `main.conf` covered above, the following files can be used to
configure nmail.

Configuration files are rewritten when nmail exits. If a file has been
modified externally while nmail is running, it is left untouched, and any
settings changed in the user interface during that session are discarded.

~/.config/nmail/ui.conf
-----------------------
This configuration file controls the UI aspects of nmail. Default configuration
file (platform-dependent defaults are left empty below):

    align_header_labels=1
    attachment_indicator=📎
    automove_trash_allow=1
    bottom_reply=0
    cancel_without_confirm=0
    colors_enabled=1
    compact_header_show_self=1
    compose_backup_interval_sec=10
    compose_line_wrap=0
    delete_without_confirm=0
    full_header_include_local=0
    help_enabled=1
    invalid_input_notify=1
    localized_subject_prefixes=
    markdown_html_compose=0
    markdown_view=1
    markdown_view_links=1
    new_msg_bell=1
    persist_file_selection_dir=1
    persist_find_query=0
    persist_folder_filter=1
    persist_search_query=0
    persist_selection_on_sortfilter_change=1
    persist_sortfilter=1
    plain_text=0
    plain_view_links=1
    postpone_without_confirm=0
    quit_without_confirm=1
    respect_format_flowed=1
    rewrap_quoted_lines=1
    search_show_folder=1
    send_without_confirm=0
    show_compact_header=1
    show_embedded_images=1
    show_progress=1
    show_rich_header=0
    signature=0
    tab_size=8
    terminal_title=
    top_bar_show_message_count=0
    top_bar_show_version=0
    unread_indicator=N
    unwrap_quoted_lines=1

### align_header_labels

Controls whether header field labels in message view shall be padded so
that values line up, as in compose view (`To      : `), with long values
wrapped with a hanging indent. Set to `0` for unaligned labels (`To: `) as
in alpine (default enabled).

### attachment_indicator

Controls which character to indicate that an email has attachments
(default: `📎`). For a more plain layout one can use an ascii character: `+`.

### automove_trash_allow

Specifies whether trash folder may be selected as automove target folder.

### bottom_reply

Controls whether to reply at the bottom of emails (default disabled).

### cancel_without_confirm

Allow cancelling email compose without confirmation prompt (default disabled).

### colors_enabled

Enable terminal color output (default enabled).

### compact_header_show_self

Specify whether compact headers (see `show_compact_header`) shall show the
header line holding one's own address when viewing an email, i.e. the `To`
line, or the `From` line for emails in the sent folder. Supported options:

    0 = never show
    1 = show only if containing other address(es) than own address, or if
        the email has other recipients in Cc / Bcc (default)
    2 = always show

### compose_backup_interval_sec

Specify interval in seconds for local backups during compose (default 10).
If the system running nmail is unexpectedly shut down while user is composing
an email, then upon next nmail startup any backed-up compose message will be
automatically uploaded to the draft folder.
Setting this parameter to 0 disables local backups.

### compose_line_wrap

Specify how nmail shall wrap lines in outgoing emails. Supported options:

    0 = none (default)
    1 = using format=flowed
    2 = hard wrap at 72 chars width

### delete_without_confirm

Allow deleting emails (moving to trash folder) without confirmation
prompt (default disabled).

### full_header_include_local

While viewing full headers (by pressing `h`) nmail displays RFC 822 headers
by default. This parameter allows enabling nmail to also display local /
internal header fields, such as server timestamp. Default disabled.

### help_enabled

Show supported keyboard shortcuts at bottom of screen (default enabled).

### invalid_input_notify

Notify user when unsupported keyboard shortcuts are input (default enabled).

### localized_subject_prefixes

Email subjects are normalized (stripped of `re:`, `fwd:`) when sorting emails
by subject, and when replying to, or forwarding an email. By default only the
English prefixes `re` and `fwd?` (regex for `fwd` and `fw`) are removed. This
parameter allows extending the removal to other localized prefixes. Example
configuration for a Swedish user:

    localized_subject_prefixes=sv,vb

For a French user:

    localized_subject_prefixes=ref,tr

For a German user:

    localized_subject_prefixes=aw,wg

### markdown_html_compose

Default value for each new email, whether nmail shall enable markdown HTML
compose. I.e. whether nmail shall generate a text/html message part based on
processing the composed message as Markdown, when sending emails from
nmail. This can be overridden on a per-email basis by pressing CTRL-N when
editing an email (default disabled).

### markdown_view

Controls whether nmail shall render basic Markdown formatting (bold, italic,
strikethrough, headings and code) in message view, for HTML emails converted
by the built-in converter, i.e. when `html_to_text_cmd` is not set. Markup
characters, such as `**`, `*`, `~~`, backticks and code block fences, are
hidden, and the text styles are configured in `colors.conf`, see
`color_bold_text`, `color_code_text`, `color_italic_text` and
`color_strike_text` (default enabled).

### markdown_view_links

Controls whether nmail shall show and allow navigating links in message view,
when `markdown_view` is enabled. Links are styled with `color_link_text` and
can be selected using `Tab` / `Shift-Tab` (`key_next_link` / `key_prev_link`),
with the selected link highlighted using `color_highlighted_link` and its URL
shown in the dialog bar. As in message find, stepping past the last or first
link leaves no link selected. Pressing `Enter` (`key_open_link`) opens the
selected link using `link_open_cmd`, except `mailto:` links which start
composing a message to the address (with any `cc`, `bcc`, `subject` and `body`
fields of the link). The built-in converter keeps link URLs in the
converted text as Markdown reference links (`[text][1]` with `[1]: url` at the
end), which are hidden in message view but included in quoted replies
(default enabled).

### new_msg_bell

Indicate new messages with terminal bell (default enabled).

### persist_file_selection_dir

Determines whether file selection view shall remember previous directory
(default enabled).

### persist_find_query

Controls whether to start with previous find query when performing repeated
find queries (default disabled).

### persist_folder_filter

Determines whether to persist move-to-folder list filter (default enabled).

### persist_search_query

Controls whether to start with previous search query when performing repeated
search queries (default disabled).

### persist_selection_on_sortfilter_change

Determines whether to keep current message list selection when
filtering/sorting mode is changed (default enabled).

### persist_sortfilter

Specifies whether each folder listing shall persist its filtering/sorting
mode (default enabled).

### picker_width

Width of the address book, file and folder pickers. A value up to 1.0 is a
fraction of the terminal width excluding margins (e.g. `0.618` or `61.8%`), a
whole number of 2 or more is a number of columns. The folder list narrows to
fit its folder names. The address book shows each address after its name in
`color_address_text`. Set to `0` for the classic full width layout (default
`58`).

### plain_text

Determines whether showing plain text (vs. html converted to text) is
preferred. If the preferred email part is not present, nmail automatically
attempts to show the other. This option can be re-configured at run-time
by pressing `t` when viewing an email (default disabled).

### plain_view_links

Controls whether nmail shall detect and allow navigating `http://`, `https://`
and `mailto:` links in message view, when the message is not shown with
`markdown_view` (e.g. plain text messages). Links wrapped onto the next line by
nmail are detected as one link. Links are styled, selected and opened as
described for `markdown_view_links` (default enabled).

### postpone_without_confirm

Allow postponing email compose without confirmation prompt (default disabled).

### quit_without_confirm

Allow exiting nmail without confirmation prompt (default enabled).

### respect_format_flowed

Specify whether nmail shall respect email line wrapping of format=flowed
type (default enabled).

### rewrap_quoted_lines

Control whether nmail shall rewrap quoted lines (default enabled).

### search_show_folder

Determines whether folder name should be shown in search results. This option
can be re-configured at run-time by pressing `\` when viewing search results
(default enabled).

### send_without_confirm

Allow sending email during compose without confirmation prompt (default
disabled).

### show_compact_header

Determines whether to show compact headers when viewing an email, i.e. only
names (without addresses), no Reply-To, and header lines truncated to fit the
screen width. This option can be re-configured at run-time by pressing `H`
when viewing an email (default enabled).

### show_embedded_images

Determines whether to show embedded images in text/html part when viewing it
using external viewer; press right arrow when viewing a message to go to parts
view, and then select the text/html part and press right arrow again (default
enabled).

### show_progress

Specify how nmail shall show progress indication when fetching or indexing
emails. Supported options:

    0 = disabled
    1 = show floating point percentage (default)
    2 = show integer percentage

### show_rich_header

Determines whether to show rich headers (bcc field) during email compose. This
option can be re-configured at run-time by pressing `CTRL-R` when composing
an email (default disabled).

### signature

Determines whether to suffix emails with a signature (default disabled). When
enabled, nmail will use `~/.config/nmail/signature.txt` if present, or
otherwise use `~/.signature` for signature plain text content. When composing
markdown formatted emails, nmail will use `~/.config/nmail/signature.html` if
present, for the html part, and otherwise simply convert the plain text
signature to html.

Note: For **custom html** signature to work properly, the plain text signature
should not be present more than once in the composed message, thus a very short
plain text signature may not be ideal.

Example signature files: [signature.txt](/doc/signature.txt),
[signature.html](/doc/signature.html)

### tab_size

Tabs are expanded to spaces when viewed in nmail. This parameter controls the
space between tab stops (default 8).

### terminal_title

Specifies custom terminal title, ex: `terminal_title=d99kris@email.com`

### top_bar_show_message_count

Specifies whether to display current folder message count in the top bar.

### top_bar_show_version

Specifies whether nmail shall display version number in the top bar.

### unread_indicator

Controls which character to indicate that an email is unread (default: `N`).
For a more graphical interface, an emoji such as `✉` can be used.

### unwrap_quoted_lines

Specifies whether nmail shall unwrap quoted lines before wrapping them when
composing a message reply.


~/.config/nmail/key.conf
------------------------
This configuration file holds user interface key bindings. Default content:

    key_auto_move=m
    key_back=,
    key_backspace=KEY_BACKSPACE
    key_backspace_alt=KEY_BACKSPACE_ALT
    key_backward_kill_word=\33\177
    key_backward_word=\33\133\61\73\63\104,\33\142,\33\133\61\73\71\104,\33\33\133\104,\33\33\117\104
    key_begin_line=KEY_CTRLA
    key_cancel=KEY_CTRLC
    key_compose=c
    key_compose_copy=C
    key_delete=d
    key_delete_char=KEY_DC
    key_delete_char_after_cursor=KEY_CTRLD
    key_delete_line_after_cursor=KEY_CTRLK
    key_delete_line_before_cursor=KEY_CTRLU
    key_down=KEY_DOWN
    key_end=KEY_END
    key_end_line=KEY_CTRLE
    key_enter=KEY_ENTER
    key_export=x
    key_ext_editor=KEY_CTRLW
    key_ext_html_preview=KEY_CTRLV
    key_ext_html_viewer=v
    key_ext_msg_viewer=w
    key_ext_pager=e
    key_filter_show_current_date=3
    key_filter_show_current_name=4
    key_filter_show_current_subject=5
    key_filter_show_has_attachments=2
    key_filter_show_unread=1
    key_filter_sort_reset=`
    key_find=/
    key_find_next=?
    key_forward=f
    key_forward_attached=F
    key_forward_word=\33\133\61\73\63\103,\33\146,\33\133\61\73\71\103,\33\33\133\103,\33\33\117\103
    key_goto_folder=g
    key_goto_inbox=i
    key_home=KEY_HOME
    key_import=z
    key_jump_to=j
    key_kill_word=\33\133\63\73\63\176,\33\50,\33\33\133\63\176
    key_left=KEY_LEFT
    key_move=M
    key_next_link=KEY_TAB
    key_next_msg=n
    key_next_page=KEY_NPAGE
    key_next_page_compose=KEY_NPAGE
    key_open=.
    key_open_link=KEY_RETURN
    key_othercmd_help=o
    key_postpone=KEY_CTRLO
    key_prev_link=KEY_BTAB
    key_prev_msg=p
    key_prev_page=KEY_PPAGE
    key_prev_page_compose=KEY_PPAGE
    key_quit=q
    key_refresh=l
    key_reply_all=r
    key_reply_sender=R
    key_return=KEY_RETURN
    key_rich_header=KEY_CTRLR
    key_right=KEY_RIGHT
    key_save_file=s
    key_save_markdown=S
    key_search=/
    key_search_current_name=-
    key_search_current_subject==
    key_search_server='
    key_search_show_folder=
    key_select_all=a
    key_select_item=KEY_SPACE
    key_send=KEY_CTRLX
    key_sort_date=#
    key_sort_has_attachments=@
    key_sort_name=$
    key_sort_subject=%
    key_sort_unread=!
    key_space=KEY_SPACE
    key_spell=KEY_CTRLS
    key_sync=s
    key_tab=KEY_TAB
    key_terminal_resize=KEY_RESIZE
    key_to_select=KEY_CTRLT
    key_toggle_compact_header=H
    key_toggle_full_header=h
    key_toggle_markdown_compose=KEY_CTRLN
    key_toggle_text_html=t
    key_toggle_unread=u
    key_up=KEY_UP

The key bindings may be specified in the following formats:
- Ncurses macro (ex: `KEY_CTRLK`)
- Hex key code (ex: `0x22e`)
- Octal key code sequence (ex: `\033\177`)
- Comma-separated list of octal key code sequences, for binding a function to
  the different sequences sent by different terminals
  (ex: `\33\133\61\73\63\104,\33\142`)
- Plain-text lower-case ASCII (ex: `r`)
- Disable key binding (`KEY_NONE`)

To determine the key code sequence for a key, one can run nmail in key code
dump mode `nmail -k` which will output the octal code, and ncurses macro name
(if present). For keys recognized by ncurses, the terminal key code sequence
is also shown in parentheses, ex: `\4001050 (\33\133\61\73\63\104)`. Prefer
using the sequence in parentheses when present, as the octal code preceding
it (ex: `\4001050`) varies between terminals and ncurses versions.


~/.config/nmail/colors.conf
---------------------------
This configuration file controls the color theme of nmail. For this
configuration to take effect, `colors_enabled=1` must be set in
`~/.config/nmail/ui.conf`.

nmail comes with a set of bundled color themes, which can be installed using
`nmail --theme`. Without a theme name it presents a list of available themes
to select from:

    nmail --theme

A theme may also be specified directly, for example:

    nmail --theme pastel-blue

Available themes:

    default
    catppuccin-macchiato
    dracula
    pastel-blue
    terracotta

The theme is written to `~/.config/nmail/colors.conf`, overwriting any
existing file. A running nmail instance needs to be restarted for the theme to
take effect.

See the [Themes wiki-page](https://github.com/d99kris/nmail/wiki/Themes) for
example screenshots. The theme files are available in the source package
under the `themes` directory and also listed in `themes/index.txt`.

### Manual configuration

Alternatively one may manually edit `colors.conf`. Colors may
be specified using standard palette names (`black`, `red`, `green`, `yellow`,
`blue`, `magenta`, `cyan`, `white`, `gray`, `bright_red`, `bright_green`,
`bright_yellow`, `bright_blue`, `bright_magenta`, `bright_cyan` and
`bright_white`) or using integer palette numbers (`0` - `255`, where `16` -
`255` are the standard xterm 256-color palette).

To use default terminal color, leave the color empty or set it to `normal`.
To use inverted / reverse color set both `fg` and `bg` values to `reverse`.

For terminals supporting custom palettes it is also possible to specify colors
using six digit hex format with `0x` prefix, e.g. `0xa0a0a0`. For each item
background `_bg` and foreground `_fg` can be specified. Except for regular
text, a text attribute `_attr` can also be specified: `bold`, `dim`, `italic`,
`reverse` or `underline` (leave empty or set to `normal` for none). Default
configuration file:

    color_address_text_attr=
    color_address_text_bg=
    color_address_text_fg=gray
    color_bold_text_attr=
    color_bold_text_bg=
    color_bold_text_fg=
    color_code_text_attr=
    color_code_text_bg=
    color_code_text_fg=
    color_dialog_attr=
    color_dialog_bg=reverse
    color_dialog_fg=reverse
    color_header_name_attr=
    color_header_name_bg=
    color_header_name_fg=
    color_help_desc_attr=
    color_help_desc_bg=
    color_help_desc_fg=
    color_help_keys_attr=
    color_help_keys_bg=reverse
    color_help_keys_fg=reverse
    color_hidden_file_attr=
    color_hidden_file_bg=
    color_hidden_file_fg=gray
    color_highlighted_link_attr=
    color_highlighted_link_bg=reverse
    color_highlighted_link_fg=reverse
    color_highlighted_text_attr=
    color_highlighted_text_bg=reverse
    color_highlighted_text_fg=reverse
    color_italic_text_attr=
    color_italic_text_bg=
    color_italic_text_fg=
    color_link_text_attr=underline
    color_link_text_bg=
    color_link_text_fg=
    color_quoted_text_attr=
    color_quoted_text_bg=
    color_quoted_text_fg=gray
    color_regular_text_bg=
    color_regular_text_fg=
    color_selected_item_attr=
    color_selected_item_bg=
    color_selected_item_fg=gray
    color_signature_text_attr=
    color_signature_text_bg=
    color_signature_text_fg=
    color_strike_text_attr=
    color_strike_text_bg=
    color_strike_text_fg=gray
    color_top_bar_attr=
    color_top_bar_bg=reverse
    color_top_bar_fg=reverse

### color_address_text

Email address following the name in address book list, i.e.
`<jdoe@example.com>` in `John Doe <jdoe@example.com>`. Set
`color_address_text_fg=` (empty) to show it as regular text.

### color_bold_text

Markdown bold text and headings in message view, when `markdown_view` is
enabled. Set `color_bold_text_attr=bold` to show it using terminal bold.

### color_code_text

Markdown code spans and code blocks in message view, when `markdown_view` is
enabled.

### color_dialog

User prompt dialogs and notifications at bottom of the screen, just above the
help bar.

### color_header_name

Header field names, such as `From` and `Subject`, in message view (including
full header view) and compose view.

### color_help_desc

Help shortcut description texts at bottom of the screen, i.e. `Compose` in
`C Compose`.

### color_help_keys

Help shortcut key binding texts at bottom of the screen, i.e. `C` in
`C Compose`.

### color_hidden_file

Hidden files (names starting with `.`) in file selection list.

### color_highlighted_link

Selected link in message view, when `markdown_view_links` or `plain_view_links`
is enabled. Applied on top of `color_link_text`.

### color_highlighted_text

Highlighted text, such as current message in message view, current folder in
folder list, text strings found in message find, etc.

### color_italic_text

Markdown italic text in message view, when `markdown_view` is enabled. Set
`color_italic_text_attr=italic` to show it using terminal italic (shown as
underline on terminals not supporting italic).

### color_link_text

Links in message view, when `markdown_view_links` or `plain_view_links` is
enabled.

### color_quoted_text

Quoted message text (lines starting with `>`).

### color_regular_text

Default text color.

### color_selected_item

Selected messages in message list view.

### color_signature_text

Email signature in message view, i.e. from the first unquoted signature
separator line (`-- `, `--` or `—` as used by GitHub / GitLab notifications)
to the end of the message. Quoted lines keep their `color_quoted_text` style.

### color_strike_text

Markdown strikethrough text in message view, when `markdown_view` is enabled.

### color_top_bar

Top / title bar.


~/.config/nmail/auth.conf
-------------------------
This configuration file allows users to set up custom OAuth 2.0 client id and
client secret. If not specified, nmail uses its own application id and secret.
Refer to [OAuth 2.0](/doc/OAUTH2.md#custom-oauth-20-application) for details.
Default configuration file:

    oauth2_client_id=
    oauth2_client_secret=

### oauth2_client_id

Custom OAuth 2.0 client id.

### oauth2_client_secret

Custom OAuth 2.0 client secret.


Email Service Providers
=======================

Gmail Prerequisites
-------------------
Gmail prevents IMAP access by default.

In order to enable IMAP access go to the Gmail web interface - typically
[mail.google.com](https://mail.google.com) - and navigate to
`Settings -> Forwarding and POP/IMAP -> IMAP access` and select: `Enable IMAP`

### Password Authentication
Gmail prevents password authentication by default. To enable
password-authenticated IMAP access, one must set up an "app password".

To set up an "app password", navigate to
[https://myaccount.google.com/apppasswords](https://myaccount.google.com/apppasswords)
and select app "Mail" and an appropriate device, e.g. "Mac", then click
Generate.

### OAuth 2.0 Authentication
Gmail OAuth 2.0 access with nmail currently requires an invite. Refer to
[OAuth 2.0](/doc/OAUTH2.md#gmail-invite) for details.


Accessing Email Cache using Other Email Clients
===============================================

The nmail message cache may be exported to the Maildir format using the
following command:

    nmail --export ~/Maildir

A basic `~/.muttrc` config file for reading the exported Maildir in `mutt`:

    set mbox_type=Maildir
    set spoolfile="~/Maildir"
    set folder="~/Maildir"
    set mask=".*"

Note: nmail is not designed for working with other email clients; this export
option is mainly available as a data recovery option in case access to an
email account is lost, and one needs a local Maildir archive to import into
a new email account. Such import is not supported by nmail, but is supported
by some other email clients, like Thunderbird.


Technical Details
=================

Third-party Libraries
---------------------
nmail is implemented in C++. Its source tree includes the source code from the
following third-party libraries:

- [apathy](https://github.com/dlecocq/apathy) -
  Copyright 2013 Dan Lecocq - [MIT License](/ext/apathy/LICENSE)
- [cereal](https://github.com/USCiLab/cereal) -
  Copyright 2014 Randolph Voorhies, Shane Grant - [BSD-3 License](/ext/cereal/LICENSE)
- [cxx-prettyprint](https://github.com/louisdx/cxx-prettyprint) -
  Copyright 2010 Louis Delacroix - [Boost License](/ext/cxx-prettyprint/LICENSE_1_0.txt)
- [cyrus-imap](https://opensource.apple.com/source/CyrusIMAP/CyrusIMAP-156.9/cyrus_imap) -
  Copyright 1994-2000 Carnegie Mellon University - [BSD-3 License](/ext/cyrus-imap/COPYRIGHT)
- [lexbor](https://github.com/lexbor/lexbor) -
  Copyright 2018-2020 Alexander Borisov - [Apache-2.0 License](/ext/nhtmlmd/ext/lexbor/LICENSE)
- [libetpan](https://github.com/dinhvh/libetpan) -
  Copyright 2001-2005 Dinh Viet Hoa - [BSD-3 License](/ext/libetpan/COPYRIGHT)
- [md4c](https://github.com/mity/md4c) -
  Copyright 2016-2026 Martin Mitáš - [MIT License](/ext/nhtmlmd/ext/md4c/LICENSE.md)
- [sqlite_modern_cpp](https://github.com/SqliteModernCpp/sqlite_modern_cpp) -
  Copyright 2017 aminroosta - [MIT License](/ext/sqlite_modern_cpp/License.txt)
- [utfcpp](https://github.com/nemtrif/utfcpp) -
  Copyright 2006 Nemanja Trifunovic - [Boost License](/ext/utfcpp/LICENSE)

Binaries are distributed with a combined THIRD_PARTY_LICENSES file.

Code Formatting
---------------
Uncrustify is used to maintain consistent source code formatting, example:

    ./make.sh src


Privacy
=======

Refer to the [Privacy Policy](/doc/PRIVACY.md) for details.


License
=======

Source is distributed under the [MIT license](/LICENSE).

Binaries are distributed under the [GNU GPL v2 license](/LICENSE.GPL-2.0).


Keywords
========

alternative to alpine, command line, console-based, email client, linux,
macos, ncurses, terminal-based.
