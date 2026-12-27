# S012: Programs can use the mouse

- **Status:** In review · **Order:** 13 · **Depends on:** S011

## Story

As a user, I want to click, scroll and drag in programs such as htop, vim and tmux.

## Acceptance scenarios

**Scenario: clicks and wheel**
- Given a program that asked for mouse events
- When I click, drag or scroll
- Then it receives the right event with cell and modifier keys, in the format it asked for

**Scenario: selecting anyway**
- When I hold Shift while dragging
- Then LARP selects text and the program receives nothing

**Scenario: pointer**
- Given a program that receives mouse events
- Then the pointer is an arrow, and an I-beam again while Shift is held for selecting

**Scenario: focus**
- Given a program that asked for focus events
- When the window gains or loses focus, the program is told

**Scenario: program ends**
- When the program ends and switches the mouse off
- Then selecting works as before

## Tests

- Core: a table of events, modes and expected bytes, including positions beyond column 223.

## Notes

- Supported are the modes 1000, 1002 and 1003 with the format 1006 or the older one with single bytes. The
  formats 1005 and 1015 are not: they are outdated, and programs that know them ask for 1006 as well.
- The older format cannot write places beyond row or column 223. LARP sends nothing for them, because another
  place would arrive.
- One notch of the wheel is one event, also on a touchpad: there the setting for rows per notch counts.
- While you look back in the output, the mouse belongs to LARP, because the program does not know those rows.
- A program that crashes without switching the mouse off leaves it on, as in other terminals. Shift still
  selects, and `reset` ends it.
