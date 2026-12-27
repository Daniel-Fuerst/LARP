# ADR 0002: Four layers as separate packages

- **Status:** Accepted 2026-12-27
- **Date:** 2026-12-27
- **Deciders:** project owner

## Context

Adding a feature should stay a small, local change, and most logic should be testable without a window.
Blood packages can help enforce that. Checked with a test workspace on 0.0.25:

- Only a program's `main` or a test can open full system access.
- A package without an `ffi` entry cannot open C functions, even if it declares them.
- A function that needs the system must say so in its signature (`needs { ... }`).
- **Gap:** `blood check` accepts a function in `core` that *asks* for file access, even with `caps: []`.

## Decision

One workspace with four packages. Each may use only the ones above it in this table:

| Package | Job | System access |
|---|---|---|
| `larp.core` | Escape sequences, screen, scrollback, selection, key and mouse encoding, settings, themes | none |
| `larp.render` | Turns screen cells, glyphs and theme values into pixels in a buffer | none |
| `larp.platform` | Wayland window, keyboard, clipboard, font loading, pseudo-terminal, file reading | all C and `std.Unsafe` |
| `larp.app` | `main`, event loop, connects the others | only through `platform` |

- `core` and `render` set `caps: []`. A lint test closes the gap: it refuses `needs` with a system
  service, `extern service` and `std.Unsafe` in both.
- `core` works on plain values: bytes in, changed rows and reply bytes out.
- `render` gets glyph images through a small interface. Tests supply fixed glyphs, so expected images do
  not depend on installed fonts.
- `platform` hands out simple events (key, pointer, resize, output, closed). No Wayland type leaves it.
- Tests can replace every platform service.

## Consequences

- Most tests need neither a window nor a shell and stay fast.
- Another platform means a second `platform`, without changes to `core` and `render`.
- Some data is copied at the borders. The benchmarks watch that cost.

## Reconsider if

- a border shows up as a measurable cost in the latency benchmark;
- a normal feature regularly needs changes in all four packages.
