# S001: Program output becomes a correct screen

- **Status:** In review · **Order:** 2 · **Depends on:** S000

## Story

As a user, I want the output of programs to end up in the right place with the right attributes, so
that what I see is what the program meant.

## Acceptance scenarios

**Scenario: plain text**
- Given a screen of 80x24
- When the program prints text with line breaks, tabs and more than 80 characters in a line
- Then the text wraps and scrolls as in xterm

**Scenario: cursor movement, erasing and colours**
- When the program moves the cursor, erases parts, inserts or deletes lines, sets a scroll region or
  changes colours (16, 256 and true colour)
- Then every cell holds the expected character and attributes

**Scenario: alternate screen**
- When a program switches to the alternate screen and back
- Then the earlier content and cursor position are restored

**Scenario: any split of the input**
- Given any output, cut into pieces at arbitrary places, also inside a sequence or a character
- Then the resulting screen is the same as when it arrives in one piece

**Scenario: hostile input**
- Given arbitrary bytes, including invalid UTF-8, huge numbers and endless sequences
- Then nothing crashes, memory stays within its limits and later text is shown correctly

**Scenario: only changed rows are reported**
- When one character is printed
- Then exactly that row is marked as changed

## Tests

- Core tests per sequence, fuzz tests for the last scenarios.
- Benchmark: throughput for plain text, coloured text and heavy cursor movement. The target is set here
  from the first measurements.

## Notes

- Only `larp.core`, no window yet. Starts `docs/sequences.md`.
- Wide characters take two cells from the beginning; drawing them properly is S014. Characters without
  width are left out until then.
- The throughput targets are in `docs/benchmarks.md`, the supported sequences in `docs/sequences.md`.
- Nothing here is drawn, so there are no theme values.
