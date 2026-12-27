# ADR 0005: Settings and themes as small TOML files

- **Status:** Accepted 2026-12-27
- **Date:** 2026-12-27
- **Deciders:** project owner

## Context

Themes and cursors are core features. The files must be easy to edit and share, give clear errors, and
cost almost nothing at startup. ADR 0001 rules out Blood packages, so we need a format we can read
ourselves.

## Options

1. **A subset of TOML.** Familiar, highlighted by most editors, small to parse.
2. **Own `key = value` format.** Smallest, but one more format to learn.
3. **JSON.** No comments, unpleasant to edit by hand.
4. **Blood source as configuration.** Would need the compiler at runtime.

## Decision

Option 1. Every LARP file is valid TOML, but LARP reads only tables, strings, whole and decimal numbers,
true/false and lists of strings. Anything else is an error with file, line and an explanation.

- Settings: `$XDG_CONFIG_HOME/larp/larp.toml`. Themes: `$XDG_CONFIG_HOME/larp/themes/NAME.toml`.
- LARP runs without any file. The built-in `larp-dark` and `larp-light` are part of the program.
- The settings name one theme; without it, `larp-dark` is used. Following the desktop's light or dark mode
  is left out, because it would need D-Bus, a further dependency.
- Themes hold colours and sizes of visible elements. Behaviour, such as which cursor shape is used,
  is a setting. A theme never changes behaviour.
- Specific values default to general ones, for example text under the cursor to the background.
- Unknown keys give a warning with the closest known name. A wrong value falls back to its default, the
  rest of the file still applies.
- Both files are watched. A saved change applies to the open window; if it is broken, the last good state
  stays and the error is shown.
- Each value is declared once, with name, type and default. Reading, checking and the completeness test
  of `docs/theming.md` all use that list.

Example theme:

```toml
name = "Example"

[colors]
foreground = "#cdd6f4"
background = "#1e1e2e"

[ansi]
red = "#f38ba8"
bright_red = "#f5a3b7"

[cursor]
color = "#f5e0dc"
text = "#1e1e2e"
thickness = 2
```

## Consequences

- We maintain a small parser. It is part of `core`, tested and fuzzed.
- Themes for other terminals need converting. A converter could be a later story.

## Reconsider if

- settings outgrow the subset;
- reading the files takes a noticeable part of the startup budget.
