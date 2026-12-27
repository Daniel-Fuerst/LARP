# S004: Typing reaches the shell

- **Status:** In review · **Order:** 5 · **Depends on:** S003

## Story

As a user, I want every key to do what I expect in the shell and in programs, with my keyboard layout.

## Acceptance scenarios

**Scenario: text**
- Given a German keyboard layout
- When I type `ä`, `@`, `€` or a dead key followed by a letter
- Then exactly these characters reach the shell as UTF-8

**Scenario: special keys**
- When I press arrows, Home, End, Page Up, Page Down, Delete or F1 to F12, with or without Shift, Ctrl
  and Alt
- Then the shell receives the same sequences as from xterm, also in application cursor mode

**Scenario: control keys**
- When I press Ctrl+C, Ctrl+D, Ctrl+Z or Ctrl+R
- Then the shell reacts as in any terminal

**Scenario: key repeat**
- When I hold a key
- Then it repeats with the delay and speed set in the desktop, and stops on release or loss of focus

**Scenario: typing during heavy output**
- Given a program that prints without pause
- When I press Ctrl+C
- Then it reaches the program without noticeable delay

**Scenario: a program that does not read**
- Given a program that ignores its input
- When I keep typing
- Then LARP stays responsive and its buffer stays limited

## Tests

- Core: a table of keys, modes and expected bytes.
- Platform: layouts through `xkbcommon` with fixed keymaps.
- App: real key presses through KWin's input injection, from the compositor to the program and back.

## Notes

- The keypad always sends what is printed on its keys. Application keypad mode (`ESC =`) is not supported;
  see `unrefined.md`.
- LARP keeps at most 1 MB of input for a program that does not read. Further input is dropped.
- The layout is read after the first frame, because that takes longer than the frame may wait. The table
  for dead keys is read with the first dead key.
