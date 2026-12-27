# S014: Wide characters, fallback fonts and emoji

- **Status:** Confirmed · **Order:** 15 · **Depends on:** S013

## Story

As a user, I want to see Japanese text, symbols and emoji even if my main font lacks them.

## Acceptance scenarios

**Scenario: wide characters**
- When a program prints `一言`
- Then each character takes two cells and the text after it is in the right column

**Scenario: fallback font**
- Given a character missing in the main font
- Then it comes from a suitable installed font; if there is none, a placeholder is shown

**Scenario: emoji**
- When a program prints emoji, also with skin tone or joined from several parts
- Then they are in colour and take the expected number of cells

**Scenario: combined characters**
- When a letter is followed by combining accents
- Then they are drawn together, selected together and copied unchanged

**Scenario: no stalls**
- When a missing character appears for the first time
- Then searching for a font does not block typing; the character appears as soon as it is found

## Tests

- Core: widths and combinations against tables of the Unicode version in Blood's standard library.
- Render: images with test fonts.

## Notes

- Shaping for scripts such as Arabic or Devanagari and ligatures need HarfBuzz and are not part of this.
