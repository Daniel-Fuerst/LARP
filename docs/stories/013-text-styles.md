# S013: Bold, italic, underlines and line drawing

- **Status:** In review · **Order:** 14 · **Depends on:** S008

## Story

As a user, I want text styles and frames to look right, so that programs are pleasant to read.

## Acceptance scenarios

**Scenario: styles**
- When a program prints bold, dim, italic, inverse, struck-through or hidden text
- Then it looks that way, using the bold and italic files of the font where they exist

**Scenario: underlines**
- When a program asks for a single, double, curly, dotted or dashed underline, also in its own colour
- Then it is drawn that way and does not touch neighbouring rows

**Scenario: frames without gaps**
- When a program draws boxes, blocks, shades or Powerline symbols
- Then the lines meet exactly at every font size and display scale

**Scenario: startup**
- Then bold and italic files are loaded only when they are first needed

## Tests

- Render: images per style and for joined frames at several sizes.

## Notes

- Frames and blocks are drawn by LARP, not taken from the font.
- Theme values: thickness and position of underline and strike-through, strength of dim text.
- LARP draws U+2500 to U+259F and the Powerline symbols U+E0B0 to U+E0B4 and U+E0B6. Others come from the font.
- If a font has no bold or italic file, its letters are made thicker or slanted.
- Every underline moves up as far as needed to stay in its row. The colour is that of the text unless the
  program chose one.
- Blinking text (SGR 5) does not blink. Nothing in the brief asks for it, and it would keep an idle window busy.
