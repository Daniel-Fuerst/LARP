# ADR 0004: Own terminal core and pseudo-terminal

- **Status:** Accepted 2026-12-27 (own implementation: decided by the owner, 2026-12-27)
- **Date:** 2026-12-27
- **Deciders:** project owner

## Context

Blood ships `vt` (terminal emulation) and `pty` (starting a shell). Using them would be quicker, but the
owner wants full control. They would also tie the heart of LARP to code that changes almost daily.

A small test started `/bin/sh` on a pseudo-terminal in pure Blood in about 0.15 ms, with the right
window size and a working controlling terminal. A toy parser handled about 1,500 MB/s. A real parser does
much more per byte, so that figure only shows that Blood is not the limit.

## Decision

We write both ourselves. Blood's packages are not used and their code is not copied.

**Parser**
- A table-driven state machine after the well-known VT500 design, with a fast path for plain text.
- It takes bytes in any portions, keeps its state between calls and replaces invalid UTF-8.
- It only recognises sequences. What they do lives in separate handlers, one small unit per sequence, so
  adding one leaves the others untouched.

**Screen**
- Rows of 8-byte cells: character, reference to a style, width flags. Combined characters and links sit
  in side tables.
- Main screen with scrollback, alternate screen without. Scrollback has a fixed limit, 10,000 lines by
  default.
- Every change marks its row, so drawing knows what to repaint.
- Lines wrapped by the terminal are marked, so they can reflow on resize and be copied as one line.

**Pseudo-terminal**
- `posix_openpt` and `posix_spawn` with a new session. The shell opens the terminal itself, which makes it
  the controlling terminal. No code of ours runs between fork and exec.
- Signal handling is reset for the child, and no other file descriptors are passed on.

**What we claim to be**
- `TERM=xterm-256color` and `COLORTERM=truecolor`. Works over SSH without installing anything.
- `docs/sequences.md` lists every supported sequence with its test. Where behaviour is unclear, xterm
  is the reference.

## Consequences

- More work before LARP is usable every day, and edge cases will surface over time. S017 collects them
  as a standing gate.
- Full control over memory layout, speed and limits.
- `core` is a pure function of bytes to state, which suits fuzzing and exact tests.

## Reconsider if

- the core stays unreliable with everyday programs after S017 has been worked through;
- features we want need our own `TERM` entry.
