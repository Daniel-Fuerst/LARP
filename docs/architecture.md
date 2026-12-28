# Architecture

How the code is organised today. The reasons are in the [decisions](adr/).

## Packages

One workspace with the four layers (ADR 0002) and one package that measures them. Dependencies point one way.

| Folder | Package | Contains today | May use |
|---|---|---|---|
| `core/` | `larp.core` | terminal: parser, screen, sequences, keys; theme and settings; version | nothing outside itself |
| `render/` | `larp.render` | the painter: screen to pixels | `core` |
| `platform/` | `larp.platform` | pseudo-terminal and shell, window, keyboard, fonts, waiting, standard output | `core`, the system |
| `app/` | `larp.app` | `main`, options, the event loop, layer check | all three, the system only through `platform` |
| `measure/` | `larp.measure` | budgets and timings that need the real system, and recorded sessions of real programs (S017); not part of LARP | all of them |

`main` reads the command line and opens a session in `app/session.blood`.

## The event loop in `app`

`Session` owns everything that belongs to one open terminal. `take_turn` is one turn of the loop: events of
the window, at most 64 KB of output, a frame if one is due, then waiting. `Waiter.wait` is the only place
where LARP waits, and it waits without end if there is nothing to do. Tests drive the loop turn by turn.

At the start the program comes first, then the window, then the font, because program and compositor work
at the same time. The compositor decides about scale and size, so the layout has to wait for its answer.

A key press goes from `Window.next_event` through `Terminal.encode_key` to `Shell.send`. `send` never
blocks. What the program does not take at once stays in a buffer of at most 1 MB, and `Waiter.follow_input`
watches for room only while something is left. A turn reads at most one portion of output, so a key never
waits longer than that.

`change_size` (Ctrl with plus, minus, 0) and a new font in the settings both end in `reopen_font` and
`adapt_to_window`. The size of the window is only chosen by LARP when it opens and when the scale of the
display changes, so larger text means fewer columns and never a larger window.

## The terminal in `core`

`Terminal` turns the output of a program into a screen. `Terminal.with_history(columns, rows, limit)` creates it,
`feed(bytes)` takes output in pieces of any size, and `cell`, `style_of`, `cursor`, `is_changed` and
`is_wrapped` read the result. After drawing, `clear_changes` starts over.

| File in `core/` | Job |
|---|---|
| `parser.blood`, `utf8.blood` | Recognise text, control characters and sequences. A table gives action and next state for every state and byte. |
| `terminal.blood` | State of the terminal, printing, helpers for the handlers |
| `sequences/replies.blood` | Answers for the program; `app` sends them after each `feed` |
| `sequences/dispatch.blood` | Finds the handler for a sequence |
| `sequences/*.blood` | One small function per sequence, grouped by topic |
| `grid.blood` | Cells of one screen and its history: erase, insert, delete, scroll |
| `clusters.blood` | Characters of several parts. Their cells hold a number above all code points |
| `files/` | The TOML reader; `values.blood` takes declared values out of a file |
| `theme.blood`, `settings.blood` | Every theme value and every setting, declared once in `theme_from` and `settings_from` |
| `colours.blood` | The colours that count now: the theme's, or what a program chose |
| `cursor_look.blood` | Which cursor to show: settings, program, focus, blinking |
| `pointer_look.blood` | Which mouse pointer to show |
| `history.blood` | The view into the history, and emptying it |
| `selection.blood`, `clicks.blood` | Selecting text, what belongs to a word or line, and removing the selection when its text changes |
| `links.blood` | Links of programs in a table that styles refer to by number; addresses in the text; which types may open |
| `title.blood`, `bell.blood` | The cleaned title; what a bell may still cause |
| `paste.blood` | Cleans and marks pasted text, and words the question |
| `shortcuts.blood`, `zoom.blood` | Keys that LARP acts on itself; the next text size |
| `reflow.blood` | `Terminal.resize`: wraps the text anew and follows the cursor |
| `keys.blood` | What a program receives for a key |
| `mouse.blood` | What a program receives for the mouse and the focus |
| `cell.blood`, `style.blood` | A cell in 8 bytes; the table of styles that cells refer to |

**Adding a sequence:** write a function in the matching file in `sequences/`, add one line to
`dispatch.blood` (or `modes.blood` for a mode), a test, and a line in [sequences.md](sequences.md).

What to know before changing it:

- **Memory is reserved once.** `feed` never allocates; tests check that. The one exception is a program
  that sets the clipboard after the user allowed it. The size depends only on the size
  of the screen and the limit of the history. The history's memory is reserved but not touched, so it takes
  real memory only as it fills.
- **Scrolling moves row numbers, not cells.** Always find a row through `starts`. Rows that leave the main
  screen stay where they are in memory; only their number moves to `History`. So a history costs no
  throughput (`bench_s007_text_with_history`).
- **The view** (`history.blood`) is `scrolled` rows above the screen. `cell`, `is_wrapped` and `is_changed`
  answer for the view, `cursor` for the screen. While someone looks back, new rows only change `scrolled`,
  so nothing has to be drawn. The alternate screen has no history.
- **A selection** counts cells since the terminal was opened (`Grid.rows_gone`), so it stays on its text while
  rows move into the history. After each `feed` it compares one number for each selected row of the screen.
- **Style numbers are temporary.** When the table is full, `drop_unused_styles` gives the styles still in
  use new numbers. It looks at both screens and then at the history, newest rows first, until half of the
  table is in use. Whatever stores cells elsewhere later has to be included there.
- **Wide characters** are two cells, `is_wide` and `is_tail`. `split_at` keeps halves from staying behind;
  call it at both ends of a range before changing it.
- **The cursor is not part of the changed rows.** Whoever draws it compares it with the last position.
- **Links** belong to the style of a cell. `SGR 0` keeps them, only `OSC 8` ends them. The app calls
  `point_at` in every turn, so a link is only looked for while Ctrl is held.
- **A gap** is the last cell of a row in which a wide character did not fit. It is no text and goes away
  when the text is wrapped anew.

## Drawing in `render`

`Painter` keeps the last frame. Each frame takes three calls: `find_missing` lists characters without an
image, `add_glyph` supplies each one, `draw` repaints the rows that changed and `changed` names them. So
`render` needs no font, and tests supply their own.

- **Images are as large as their cells** and hold one byte per pixel: how much the character covers.
- **`Blends`** works out all 256 mixtures of two colours once and then looks them up, because text and
  background are the same for a whole cell. It keeps the last 64 pairs.
- **Everything visible comes from `Theme`.** A new element needs values there and in
  [theming.md](theming.md). Colours of the text come from the terminal, because programs can change them;
  sizes and LARP's own elements come from the painter's theme.
- **The key of an image** is the character with a bit for bold and one for italic (`form_of`).
- **`Look`** is what a style means for drawing, worked out only where the style changes within a row.
- **Frames and blocks** (`frames.blood`) never come from the font. Every line starts at `middle`, so
  neighbours meet at every size; a test compares all of them. Underlines (`text_lines.blood`) are images as
  large as a cell that are laid over the text.
- **A character without an image** is listed by `find_missing`. The caller supplies a mask, a picture in
  colour or a placeholder, or postpones it: then its place stays empty until `retry_postponed`.
- **Images in colour** share the cache with the others. The hot path passes plain numbers to
  `paint_coloured`; handing over the `Glyph` made all drawing 9 % slower.
- **Cursor shapes** are functions of their own in `cursor_shapes.blood`. A new one is a line in `draw_cursor`
  and a name in `core/cursor_look.blood`.
- **A link under the mouse** is one more kind of special cells, next to selected ones: `draw` asks once per
  row for their columns. `target.blood` draws the box with the target, and the flash of the bell on top of
  everything, which is why every change during a flash repaints the window.
- **`blend_image`** only knows the memory it works on, not `Painter`. That made drawing 10 % faster.

## Settings and themes

`app/configuration.blood` reads both files at the start and again when they change. `read_settings` and
`read_theme` in `core` turn text into values and a list of mistakes; only text that is not TOML fails.

- A declared value has a name, a type, a default and a place, all in one line. The names collected while
  reading find unknown entries and let a test compare the code with the documents.
- `FileWatcher` watches the folders and the files, because a file can be a link. A change is read after 50 ms
  without another one, because editors save in several steps.
- Mistakes go to standard error and to `Painter.show_notice`.

## The window in `platform`

| File in `platform/` | Job |
|---|---|
| `window.blood` | `Window`: events in, frames out |
| `buffers.blood` | Memory shared with the compositor; copies the lines a buffer missed |
| `wayland.blood`, `vendor/` | Calls, request numbers and tables of the protocols |
| `events.blood` | How events get from C to Blood |
| `keyboard.blood` | Key numbers to characters with xkbcommon; dead keys; repetition |
| `pointer.blood` | Wheel and touchpad: collects what belongs together. Tells the compositor the pointer's shape |
| `clipboard.blood` | Both clipboards. Text moves through pipes a part at a time, so a slow program never blocks |
| `activation.blood` | Asks for attention, and for the permission that lets a browser come to the front |
| `opening.blood` | Starts `xdg-open` for a link, without a shell |
| `files.blood` | Finds, reads and watches the files of the user |
| `font.blood`, `font_cache.blood` | The main font, bold and italic from their first use on; which file fontconfig chose |
| `fallback.blood`, `ligatures.blood` | Images of characters, from the main font or another one; accents, emoji in colour, joined emoji |
| `font_search.blood` | Asks fontconfig for other fonts in a second process |
| `waiting.blood` | `epoll` |
| `headless.blood` | A private KWin without a display and hands that press its keys, for tests and measurements |

- **No code of LARP runs inside a callback.** The library calls one function for every event. It copies the
  event into a queue in C memory, and `next_event` reads the queue later as ordinary data.
- **Adding a protocol:** put the generated table into `vendor/`, list the file in `package.blood`, add the
  interface to `vendor/addresses.c` and at the same place in `Interface`, and handle its events in
  `handle_event`.
- **Frames follow the compositor.** `can_show` is false until the last frame was shown, so a hidden window
  draws nothing. After a pause it is true, so the first change is drawn at once.
- **LARP repeats held keys itself**, as Wayland wants it. `next_deadline` says when, and nothing else
  makes LARP wake up without an event.
- **Pixels are those of the display.** The window has logical pixels only where Wayland wants them.

## The shell in `platform`

`start_command(words, size)` runs a program on a new pseudo-terminal and gives a `Shell`; `read`, `send`,
`resize`, `exit_status` and `close` work on it. Nothing in it blocks except `wait` and `close`, which waits
at most 50 ms for the program to end.

- **`System`** in `system.blood` lists every C function LARP uses. Its structures have the layout of glibc
  on x86-64.
- **The search for a font never blocks.** fontconfig needs about 15 ms for one character. `FontSearch` forks:
  the copy asks fontconfig, writes one line for each character into a pipe and ends. LARP has only one
  thread, so the copy is safe, and it never touches the window. The app draws characters for at most 4 ms
  in one frame and postpones the rest, so thousands of new characters do not hold up keys either.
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
`main.blood` runs other programs, among them the package `measure`. Its Blood version is pinned separately in `tools/package.blood` and has
to be changed together with the one in `workspace.blood`.

## Tests

- Tests sit next to the code in `*_tests.blood` and are not part of the program.
- Tests of the window start their own KWin through `headless.blood`. They need `kwin_wayland` and
  `kscreen-doctor`, but no desktop.
- `blood test` in the root covers the workspace, `blood test` in `tools/` covers the tools. `check` runs
  both.
- `blood test` reports success even if a function that no test reaches does not compile. Only
  `blood check` finds that, so always run both.
