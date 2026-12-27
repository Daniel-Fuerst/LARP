# S008: Custom colour themes and settings

- **Status:** In review · **Order:** 9 · **Depends on:** S004

## Story

As a user, I want to define my own colour themes in text files and switch between them, so that LARP
looks the way I like.

## Acceptance scenarios

**Scenario: no files**
- Given no settings
- Then LARP uses the built-in `larp-dark`; `larp-light` can be chosen by name in the settings

**Scenario: own theme**
- Given `themes/mine.toml` with some colours and `theme = "mine"` in the settings
- When LARP starts
- Then these colours are used, and all others come from the defaults

**Scenario: live change**
- Given an open window
- When I save a changed theme
- Then the window shows it at once, including text that is already there

**Scenario: mistakes**
- Given a theme with a wrong colour value or an unknown name
- Then LARP starts, uses the default for that value, and says which file, line and value is wrong

**Scenario: broken file while running**
- When I save a file that cannot be read as TOML
- Then the last working state stays and the error is shown

**Scenario: programs change colours**
- When a program changes or asks for terminal colours with the usual sequences
- Then that works for this window and never changes my files

**Scenario: everything is documented**
- Then a test fails if a theme value is missing in `docs/theming.md`, or documented but unknown

**Scenario: startup**
- Then reading settings and theme takes less than 1 ms

## Tests

- Core: reading, defaults, error messages, fuzz tests for the parser.
- Render: the same screen with two themes. Lint: no colour values in drawing code.

## Notes

- Theme values: text, bold text, background, 16 terminal colours, cursor, text under the cursor,
  selection, scroll indicator, padding.
- Settings in this story: theme, font family and size, scrollback lines, shell.
- A mistake also shows at the lower edge of the window until the next key press, with its own theme values
  `notice.*`, because a window opened from the menu has no visible standard error.
- Font, scrollback and shell apply to new windows. Changing the font of an open window is part of S015.
- The selection has its values already; S011 draws it.
