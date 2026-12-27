# S007: Scrolling back through earlier output

- **Status:** In review · **Order:** 8 · **Depends on:** S006

## Story

As a user, I want to scroll back smoothly through earlier output, even while new output arrives.

## Acceptance scenarios

**Scenario: scrolling**
- Given more output than fits on the screen
- When I use the mouse wheel, the touchpad, or Shift with Page Up and Page Down
- Then I see earlier lines, and the movement keeps up with the display

**Scenario: new output while scrolled back**
- When new lines arrive
- Then the lines I am reading stay where they are

**Scenario: back to the bottom**
- When I press a key that is sent to the shell
- Then the view returns to the newest line

**Scenario: limit**
- Given the limit of 10,000 lines
- When more lines arrive
- Then the oldest lines are dropped and memory does not grow further

**Scenario: full-screen programs without mouse support**
- Given `less` on the alternate screen
- When I turn the wheel
- Then the program receives arrow keys, so it scrolls

**Scenario: position indicator**
- When I am scrolled back
- Then a narrow indicator shows the position, with its own theme values from S008 on

## Tests

- Core tests for position and limit. Benchmark: scrolling through a full scrollback, memory when full.

## Notes

- The number of lines becomes a setting with S008.
- The wheel moves three rows for each notch. A touchpad moves by the height of the rows, in whole rows.
- The indicator is only there while the view is scrolled back.
- On the alternate screen Shift with Page Up and Page Down goes to the program.
