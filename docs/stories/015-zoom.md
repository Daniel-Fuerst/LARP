# S015: Changing the font size

- **Status:** Confirmed · **Order:** 16 · **Depends on:** S006, S013

## Story

As a user, I want to make the text larger or smaller with a key press.

## Acceptance scenarios

**Scenario: zoom**
- When I press Ctrl with plus, minus or 0
- Then the text gets larger, smaller or returns to the set size, and the program is told its new size

**Scenario: window size**
- Then the window keeps its size and the number of rows and columns changes

**Scenario: limits**
- When I keep pressing
- Then the size stops at a sensible minimum and maximum

**Scenario: font from the settings**
- When I change the font or its size in the settings
- Then the open window uses it at once; a font that does not exist gives a clear message

## Tests

- Core: size steps. Render: glyph cache is renewed. Benchmark: time for one zoom step.
