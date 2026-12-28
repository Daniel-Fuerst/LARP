# Story backlog

- **Status:** S000 to S018 confirmed by the owner on 2026-12-27
- S019 and S020 requested by the owner on 2026-12-28
- **Basis:** `docs/brief.md`, ADRs 0001–0005

The order is the proposed order of work. After S004 LARP is usable for simple things; after S012 for
daily work.

| Order | ID | Story | Depends on | Size | Status |
|---|---|---|---|---|---|
| 1 | [S000](000-skeleton.md) | Project skeleton, tests and benchmarks | – | M | Done |
| 2 | [S001](001-output-to-screen.md) | Program output becomes a correct screen | S000 | L | Done |
| 3 | [S002](002-run-a-shell.md) | A shell runs on our own pseudo-terminal | S000 | M | In review |
| 4 | [S003](003-window.md) | A window shows the shell's screen | S001, S002 | L | In review |
| 5 | [S004](004-keyboard.md) | Typing reaches the shell | S003 | M | In review |
| 5a | [S018](018-status-replies.md) | Programs get answers to their questions | S004 | S | In review |
| 6 | [S005](005-speed-budgets.md) | Startup and typing speed are checked automatically | S004 | M | In review |
| 7 | [S006](006-resize.md) | Resizing the window reflows the text | S004 | M | In review |
| 8 | [S007](007-scrollback.md) | Scrolling back through earlier output | S006 | M | In review |
| 9 | [S008](008-colour-themes.md) | Custom colour themes and settings | S004 | L | In review |
| 10 | [S009](009-cursors.md) | Different text cursors | S008 | M | In review |
| 11 | [S010](010-mouse-pointer.md) | A fitting mouse pointer | S008 | S | In review |
| 12 | [S011](011-copy-and-paste.md) | Select, copy and paste | S007, S010 | L | In review |
| 13 | [S012](012-mouse-in-programs.md) | Programs can use the mouse | S011 | S | In review |
| 14 | [S013](013-text-styles.md) | Bold, italic, underlines and line drawing | S008 | M | In review |
| 15 | [S014](014-wide-characters.md) | Wide characters, fallback fonts and emoji | S013 | L | In review |
| 16 | [S015](015-zoom.md) | Changing the font size | S006, S013 | S | In review |
| 17 | [S016](016-links-title-bell.md) | Links, window title and bell | S010, S011 | M | In review |
| 18 | [S019](019-blood-theme.md) | A built-in theme in shades of red | S008 | S | In review |
| 19 | [S020](020-logo.md) | The desktop shows the logo of LARP | S003 | S | In review |
| – | [S017](017-compatibility-gate.md) | Everyday programs work correctly | S004 | – | Standing gate |

## Conventions

- A story is written and confirmed before implementation. Confirmation may happen in conversation.
- Status: Proposed, Confirmed, In progress, In review, Done. Only the owner sets Done.
- Test names start with the story ID: `test "S001 ..."`. Benchmarks: `bench_s001_...`.
- For every story, in addition to its own scenarios: the performance budgets hold, hot paths do not
  allocate, new visible elements have documented theme values, and new sequences are listed in
  `docs/sequences.md`.
- Scope changes become new stories with their reason. Loose ideas go to `unrefined.md`.

## Later, not planned in detail

Tabs, splits, search, ligatures, images, input methods, configurable key bindings, own title bar, X11,
macOS.
