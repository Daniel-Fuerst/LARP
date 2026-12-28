# Security

A terminal shows text from anywhere, so LARP treats everything a program prints as untrusted. The rules are in
section 8 of the [brief](docs/brief.md).

## Reporting a vulnerability

Please do not open a public issue. Use **Security → Report a vulnerability** on the GitHub page of this repository. Say what
an attacker can do, and add the bytes or steps that show it.

Of special interest is output that makes LARP

- run a command, open a link or type into the shell,
- read the clipboard, or set it although the settings forbid that,
- end a bracketed paste early,
- crash, hang or use memory without a limit.

## Supported versions

There is no release yet. Fixes go to `main`.
