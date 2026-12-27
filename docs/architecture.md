# Architecture

How the code is organised today. The reasons are in the [decisions](adr/).

## Packages

One workspace with the four layers (ADR 0002) and one package that measures them. Dependencies point one way.

| Folder | Package | Contains today | May use |
|---|---|---|---|
| `core/` | `larp.core` | terminal: parser, screen, sequences; version | nothing outside itself |
| `render/` | `larp.render` | nothing yet, starts with S003 | `core` |
| `platform/` | `larp.platform` | pseudo-terminal and shell, standard output, command line | `core`, the system |
| `app/` | `larp.app` | `main`, options, layer check | all three, the system only through `platform` |
| `measure/` | `larp.measure` | timings that need the real system; not part of LARP | `platform` |

`main` starts the shell, or the program after `-e`, and passes its output on. S003 replaces that with the
window.

## The terminal in `core`

`Terminal` turns the output of a program into a screen. `Terminal.new(columns, rows)` creates it,
`feed(bytes)` takes output in pieces of any size, and `cell`, `style_of`, `cursor`, `is_changed` and
`is_wrapped` read the result. After drawing, `clear_changes` starts over.

| File in `core/` | Job |
|---|---|
| `parser.blood`, `utf8.blood` | Recognise text, control characters and sequences. A table gives action and next state for every state and byte. |
| `terminal.blood` | State of the terminal, printing, helpers for the handlers |
| `sequences/dispatch.blood` | Finds the handler for a sequence |
| `sequences/*.blood` | One small function per sequence, grouped by topic |
| `grid.blood` | Cells of one screen: erase, insert, delete, scroll |
| `cell.blood`, `style.blood` | A cell in 8 bytes; the table of styles that cells refer to |

**Adding a sequence:** write a function in the matching file in `sequences/`, add one line to
`dispatch.blood` (or `modes.blood` for a mode), a test, and a line in [sequences.md](sequences.md).

What to know before changing it:

- **Memory is reserved once.** `feed` never allocates; tests check that. The size depends only on the size
  of the screen.
- **Scrolling moves row numbers, not cells.** Always find a row through `starts`.
- **Style numbers are temporary.** When the table is full, `drop_unused_styles` gives the styles still in
  use new numbers. It looks at the cells of both screens and at nothing else. Whatever stores cells later,
  such as the scrollback of S007, has to be included there, and the table's size has to allow for it.
- **Wide characters** are two cells, `is_wide` and `is_tail`. `split_at` keeps halves from staying behind;
  call it at both ends of a range before changing it.
- **The cursor is not part of the changed rows.** Whoever draws it compares it with the last position.
- **The size is fixed** until S006 adds resizing.

## The shell in `platform`

`start_command(words, size)` runs a program on a new pseudo-terminal and gives a `Shell`; `read`, `write`,
`resize`, `exit_status` and `close` work on it. Nothing in it blocks except `wait` and `close`, which waits
at most 50 ms for the program to end.

- **`System`** in `system.blood` lists every C function LARP uses. Its structures have the layout of glibc
  on x86-64.
- **No code of ours runs between fork and exec.** `posix_spawnp` starts the session, opens the terminal,
  closes all other files and resets the signals.
- **The end is noticed through a pidfd**, not through the end of the output, because a program in the
  background can keep the terminal open.

## How the layers are enforced

Three checks together:

1. **`blood check`** reads the `caps` in each `package.blood`. With `caps: []`, `core` and `render` cannot
   open any system service themselves.
2. **The layer check** in `app/layers_tests.blood` runs with `blood test`. It covers what `blood check`
   accepts: a function that asks its caller for system access. It reads every file of `core` and
   `render`, tests included, and names file and line of
   - `needs` or `bundle` with a service from `std`, except `std.mem.Arena` and `std.test.Asserts`, which
     stay in memory. Another harmless service has to be added to `is_pure_service` on purpose;
   - `extern service`, `@c_fn`, `@export`, C files and `ffi` in the manifest;
   - `std.Unsafe`;
   - a manifest without `caps: []`.
3. **The check of `app`** in the same file. Only `main` can open `std.Unsafe` for `platform`, and Blood then
   wants `ffi: Ffi {}` in the manifest. The check allows exactly that and refuses any use of it, C
   functions and `std.ffi`.

The checks read words, not types, and ignore comments and text. The rules have their own tests with
allowed and refused examples in the same file.

## Tools

`tools/` is a separate Blood project, not part of the workspace, so the four layers stay the whole
program and nothing in them can depend on it. It holds one program with two commands, `check` and
`bench`; `README.md` and [benchmarks.md](benchmarks.md) describe them. `compare.blood` decides,
`main.blood` runs other programs. Its Blood version is pinned separately in `tools/package.blood` and has
to be changed together with the one in `workspace.blood`.

## Tests

- Tests sit next to the code in `*_tests.blood` and are not part of the program.
- `blood test` in the root covers the workspace, `blood test` in `tools/` covers the tools. `check` runs
  both.
- `blood test` reports success even if a function that no test reaches does not compile. Only
  `blood check` finds that, so always run both.
