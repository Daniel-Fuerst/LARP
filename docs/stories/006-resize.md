# S006: Resizing the window reflows the text

- **Status:** Confirmed · **Order:** 7 · **Depends on:** S004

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
