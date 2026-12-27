# S014: Wide characters, fallback fonts and emoji

- **Status:** In review · **Order:** 15 · **Depends on:** S013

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
- What belongs together follows the rules of Unicode for characters as people see them. Such a character
  has the width that Blood's standard library gives it. Some programs still count the parts one by one and
  place the text after a joined emoji wrongly; other current terminals have the same trouble with them.
- An emoji whose second cell would be behind the last column keeps one cell.
- Accents are placed by their images: in the middle, and above tall letters. Fonts say this more exactly,
  but reading that needs HarfBuzz.
- LARP reads the rules for joined emoji from the font itself, only those that replace several glyphs by one.
  If a font has no image for a combination, its first part is shown.
- Colour fonts of the newest kind (COLR version 1) are not drawn. Noto Color Emoji as Arch installs it is
  of another kind and works.
- A combined character has at most 32 parts. There is room for 16,384 different ones; if there are more, the
  oldest text loses its accents.
