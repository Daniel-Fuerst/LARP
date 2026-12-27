# S003: A window shows the shell's screen

- **Status:** Confirmed · **Order:** 4 · **Depends on:** S001, S002

## Story

As a user, I want a window with readable text, so that I can see what my shell prints.

## Acceptance scenarios

**Scenario: first window**
- When I start `larp`
- Then a window opens with background, block cursor and, as soon as the shell prints it, the prompt

**Scenario: text is drawn correctly**
- Given a screen with letters, colours and a cursor
- When it is drawn with the test font
- Then the pixels match the stored image

**Scenario: only changed rows are drawn**
- Given a drawn screen
- When one row changes
- Then only that row is redrawn and reported to the compositor

**Scenario: display scaling**
- Given a display scale of 1, 1.25 or 2
- Then text is sharp and has the right size, also after moving to another display

**Scenario: hidden or idle window**
- Given a window that is hidden, or a shell that prints nothing
- Then LARP draws nothing and uses no CPU time

**Scenario: heavy output**
- When a program prints without pause
- Then the window keeps updating and closing it still works at once

**Scenario: closing**
- When I close the window or the shell ends
- Then LARP exits, and running programs are told that the terminal is gone

**Scenario: no Wayland**
- Given a session without Wayland
- Then LARP ends with a message that says so

## Tests

- Image tests in `render` with a small test font from the repository.
- Platform tests against a headless compositor. Which one is decided here.
- Benchmarks: one row, full screen, scrolling by one line.
