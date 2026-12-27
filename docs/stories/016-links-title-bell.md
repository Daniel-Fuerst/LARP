# S016: Links, window title and bell

- **Status:** Confirmed · **Order:** 17 · **Depends on:** S010, S011

## Story

As a user, I want to open links from the terminal, see what is running in the title and notice the bell.

## Acceptance scenarios

**Scenario: open a link**
- Given a web address in the text, or a link set by a program
- When I hold Ctrl and point at it
- Then it is underlined, the pointer becomes a hand and the real target is shown; a click opens it

**Scenario: unsafe links**
- Given a link of a type that is not allowed
- Then it is not opened, and nothing in it is ever run by a shell

**Scenario: title**
- When a program sets the title
- Then the window shows it, without control characters and limited in length

**Scenario: bell**
- When a program rings the bell
- Then the window asks for attention if it has no focus, or flashes briefly if I set that
- And ringing it a thousand times has no further effect

## Tests

- Core: finding addresses, allowed types, title cleaning (also fuzzed), limit for the bell.

## Notes

- Theme values: link colour and underline, target display, flash colour.
