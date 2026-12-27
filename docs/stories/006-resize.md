# S006: Resizing the window reflows the text

- **Status:** In review · **Order:** 7 · **Depends on:** S004

## Story

As a user, I want to resize the window at any time without losing or breaking text.

## Acceptance scenarios

**Scenario: narrower and wider again**
- Given long lines that the terminal wrapped
- When I make the window narrower and then as wide as before
- Then the text is the same as at the start

**Scenario: real line breaks stay**
- Then lines the program ended itself are never joined

**Scenario: full-screen programs**
- Given vim on the alternate screen
- When I resize
- Then vim is told the new size and redraws; the alternate screen is not reflowed

**Scenario: dragging the edge**
- When I drag the window edge quickly
- Then the window follows without flicker and no unpainted area is visible

**Scenario: tiny windows**
- When the window becomes smaller than one cell
- Then nothing crashes and the text returns when it grows

## Tests

- Core: property tests with random text and sizes; no character is lost while scrollback has room.
- Benchmark: reflow of a full scrollback.
- App: real size changes through KWin, up to the size the program is told.

## Notes

- If the text filled the screen, it stays at the bottom and rows come back from the history. If there was
  free space below it, its first row stays the first.
- The terminal has at least 2 columns, because a wide character would be lost in one. A tiny window shows a
  part of it.
- Dragging a window very narrow makes many rows out of few lines. Rows beyond the limit of the history are
  lost, as in other terminals.
- With more than about 6,000 different styles in use (at 100x30), the oldest rows of the history become
  plain.
