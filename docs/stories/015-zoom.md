# S015: Changing the font size

- **Status:** In review · **Order:** 16 · **Depends on:** S006, S013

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

## Notes


## Notes

- One step is one point. Keys reach 4 to 72 points; the settings allow 4 to 200.
- Ctrl+= works like Ctrl+plus, because on many keyboards plus needs Shift.
- A size chosen with keys stays until the settings name another one, and it ends with the window.
- fontconfig never says that a font is missing but gives another one. LARP compares the names and shows
  which font it uses instead. General names such as `monospace` always count as installed.
- Measured on the reference PC: one step up to the finished frame takes 3.5 ms (median) with 10,000 rows of
  history. `larp.measure` reports it with every comparison.
