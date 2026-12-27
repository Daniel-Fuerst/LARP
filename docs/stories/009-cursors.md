# S009: Different text cursors

- **Status:** In review · **Order:** 10 · **Depends on:** S008

## Story

As a user, I want to choose how the text cursor looks, so that I find it quickly and like looking at it.

## Acceptance scenarios

**Scenario: shapes**
- Given `shape = "block"`, `"beam"`, `"underline"` or `"hollow"` in the settings
- Then the cursor has that shape; without a setting it is a block

**Scenario: look**
- When I set colour, text colour under the cursor and thickness in the theme
- Then the cursor uses them, at every display scale

**Scenario: blinking**
- Given blinking is on
- Then the cursor blinks at the set interval, stays visible while I type, and stops after a while without
  input so that LARP is idle again

**Scenario: programs change the shape**
- Given vim is set up to use a beam in insert mode
- When I switch modes
- Then the shape changes, and my own shape returns when vim ends

**Scenario: window without focus**
- When another window has the focus
- Then the cursor is hollow and does not blink; the shape for this case is a setting

**Scenario: special places**
- Given the cursor on a wide character, or hidden by the program
- Then it covers the whole character, or is not shown

## Tests

- Render: one image per shape, focus state and scale. Core: shape sequences and reset.

## Notes

- Each shape is a unit of its own, so adding one does not touch the others.
- Blinking is off by default because an idle LARP should not wake up.
- Changed cursor settings apply to open windows at once.
- The shape a program chose ends with the alternate screen, also if the program forgets to give it back.
- "Focus" is the state the compositor gives the window, not the keyboard, because it is known before the first
  frame.
