# S019: A built-in theme in shades of red

- **Status:** In review · **Order:** 18 · **Depends on:** S008

## Reason

The owner asked on 2026-12-28 for a "blood" theme that makes everything shades of red. It is built in next
to `larp-dark` and `larp-light` (ADR 0005), so it needs no file.

## Story

As a user, I want to choose a theme in which everything is a shade of red, so that LARP looks like the
language it is written in.

## Acceptance scenarios

**Scenario: choosing it**
- Given `theme = "larp-blood"` in the settings
- Then LARP uses the built-in theme, without a file in `themes/`

**Scenario: only red**
- Then in every colour of the theme red is the strongest part

**Scenario: still usable**
- Then text is as readable as in the other built-in themes
- And the 16 terminal colours differ from each other

## Tests

- Core: every colour is a shade of red; the terminal colours differ; the contrast test of S008 covers this
  theme too.

## Notes

- Sizes are those of `larp-dark`.
- Colours 16 to 255 and colours a program names itself stay as they are, as in every theme.
- "Green" and "red" of a program are both red here. They differ in brightness and tint only, so a diff is
  harder to read than in the other themes.
