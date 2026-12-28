# Project: LARP, a fast terminal emulator written in Blood

LARP is a terminal emulator for Linux on Wayland, written from scratch in the Blood programming
language. It is its own program, not a variant of an existing terminal. This brief holds the goals and
constraints; decisions are in `docs/adr/`, the work is in `docs/stories/`.

## 1. Product vision

A terminal that opens as fast as possible and feels instant in every way. It does the basics
completely and correctly, and it can be made to look the way the user wants.

First version:
- One window, one shell. Everyday programs (vim, tmux, htop, less, git) work correctly.
- Scrollback, selection, copy and paste, mouse support, resizing.
- **Custom colour themes** in plain text files.
- **Different cursors:** block, I-beam, underline and hollow, with their own colour, thickness and
  blinking; and a fitting mouse pointer (I-beam over text, arrow, hand over links).

Planned later (do not build now, but do not architect it out): tabs, splits, search, ligatures,
images, input methods, configurable key bindings, X11, macOS.

## 2. Hard constraints

1. **Blood is the language.** C appears only where Blood cannot reach a system library itself:
   generated protocol tables and small address lookups. No logic in C, no other languages.
2. **Linux with native Wayland.** No X11 or XWayland support in the first version. Everything that
   depends on the platform stays in one layer, so another platform can be added there.
3. **We own the terminal.** The escape sequence parser, screen, scrollback and pseudo-terminal code are
   our own. Blood's `vt`, `pty`, `terminal` and `ui` packages are not used.
4. **No web technology and no JavaScript**, in the program, the build, the tests or the workflow.

## 3. Dependencies

The project should stay healthy for years and stay under our control.

- **Every dependency is a long-term liability.** Add one only when it clearly beats writing the code
  ourselves, justify it in an ADR, and wrap it behind a small interface of our own.
- A dependency must be well supported and actively maintained: check releases, maintainers, users,
  documentation, licence and how it handles breaking changes.
- Accepted now: Blood's standard library and the system libraries `wayland-client`, `xkbcommon`,
  `freetype2` and `fontconfig`. No other Blood packages.
- **Blood itself is a deliberate exception.** It is early pre-alpha and changes almost daily. ADR 0001
  records why we accept that and how we limit the damage.

## 4. Performance: LARP must feel instant

Speed is the core feature. A terminal is opened constantly, often for one command. These are budgets,
not wishes:

| Situation | Budget |
|---|---|
| Process start to first visible frame (background and cursor) | aim for 15 ms, never over 30 ms |
| Key press to finished frame | under 2 ms of our own time, then shown at the next display refresh |
| Scrolling and full-screen updates | keep up with the display (165 Hz: 6 ms per frame) |
| Heavy output (`cat` of a huge file) | keyboard input and Ctrl+C keep working without noticeable delay |
| Idle | no CPU use; only a blinking cursor may wake the program |
| Memory | at most 15 MB of private memory for a new window; what the scrollback takes on top has no limit |

How to get there:
- **Do less at startup.** Load only what the first frame needs. Start the shell at the same time as the
  window, not after it. Anything slow and stable, such as the font lookup, is cached.
- **Repaint only what changed.** Changed rows only, never the whole screen for one key press.
- **Never block the event loop**, whether on the shell, the disk or the compositor. Output is read in
  limited portions so that input always gets its turn.
- **No allocation in hot paths.** Parsing, drawing and key handling reuse their buffers. Tests check it.
- **Measure, do not guess.** Benchmarks exist before features. Every change is compared with `main` on
  the same machine, and a significant regression fails the check. The startup benchmark measures kitty
  and Konsole the same way, for comparison.

## 5. Maintainability

Adding a feature should be a small, local change, never a large refactor.

- **Strict layers** (ADR 0002): `core` (logic, no system access), `render` (cells to pixels),
  `platform` (Wayland, fonts, pseudo-terminal, files), `app` (connects them). Dependencies point one
  way only.
- **Extension by addition.** Each escape sequence, cursor shape and theme value is a separate unit with
  its own tests. Adding one must not require editing the others or the event loop.
- **Stable internal interfaces.** Small and documented. A change on one side does not ripple into the
  others.
- **Unsafe code in one place.** Only `platform` calls C or uses `std.Unsafe`.
- **Document decisions.** An ADR for every significant decision, including what would make us
  reconsider. `docs/architecture.md` stays current.
- **Refactor continuously in small steps**, so no rewrite builds up.

## 6. Development method

**Test-driven.** No production code without a failing test first (red, green, refactor). Parser and
screen also get fuzz tests: arbitrary bytes, split at arbitrary places, must never crash LARP or
corrupt its state.

**Story-driven.** Small stories with Given/When/Then scenarios in `docs/stories/NNN-title.md`. Each is
written and confirmed before implementation, maps to named tests, is the smallest useful slice, and is
done only when its tests pass, the budgets hold and the owner has accepted it.

## 7. Look and themes

**Default look:** modern and flat, with a tasteful accent colour. Light and dark are built in.

- Themes are plain text files that users can edit, share and version. No rebuild needed.
- **Every visible element has its own theme values** for every property it visibly has: text,
  background, bold text, the 16 terminal colours, cursor, text under the cursor, selection, links, padding, and
  every element added later. A value may default to a more general one, so a short theme stays short.
- Hard-coded colours or sizes in drawing code are bugs.
- Adding an element includes adding its values and documenting them in `docs/theming.md`.
- A broken theme gives a clear error with file and line, and never prevents startup.
- Loading a theme must not noticeably slow startup.
- A saved change to a theme or the settings applies to open windows at once.

## 8. Security

Everything a program prints is untrusted: it may come from a log file or another machine.

- No output may make LARP run a command, open a link, or type into the shell. Replies to status
  requests never contain text the program chose, such as the window title.
- Programs may set the clipboard only if the user allows it, and may never read it.
- Pasted text cannot end bracketed paste early, and pasting several lines into a program without
  bracketed paste asks first.
- Links open only on an explicit user action, and only for allowed types.
- Limits exist for everything a program can make grow: sequence length, scrollback, titles, links.

## 9. Engineering standards

- Idiomatic Blood; `blood check` and `blood lint` without findings. Blood 0.0.25 has no formatter, so
  the style rules are in `CLAUDE.md`.
- Small, focused commits with meaningful messages. One feature per branch.
- `README.md` explains how to build, run, test and install.
- Ask before decisions that are expensive to reverse or conflict with this brief. Never silently work
  around a constraint; if one is impossible, say why and propose options.

## 10. How to work with the owner

1. ADRs and story backlog, then wait for confirmation.
2. Story by story, test first. After each: what changed, which tests were added, what is next.
