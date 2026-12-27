# S010: A fitting mouse pointer

- **Status:** In review · **Order:** 11 · **Depends on:** S008

## Story

As a user, I want the mouse pointer to show what a click will do.

## Acceptance scenarios

**Scenario: over text**
- When the pointer is over the terminal
- Then it is an I-beam; the shape is a setting, for example the normal arrow

**Scenario: typing**
- Given "hide the pointer while typing" is on
- When I type, the pointer disappears; when I move the mouse, it returns

**Scenario: desktop theme**
- Then shape and size come from the pointer theme of the desktop

## Tests

- Core: which situation gives which pointer. Platform: the request sent to the compositor.

## Notes

- Uses the `cursor-shape` protocol (ADR 0003). The arrow for programs that use the mouse
  comes with S012, the hand over links with S016.
- The setting offers an I-beam, an arrow and a crosshair. "Hidden" is no choice, so that nobody loses the
  pointer for good.
- Without the `cursor-shape` protocol the compositor chooses the pointer itself.
