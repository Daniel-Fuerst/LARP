# S016: Links, window title and bell

- **Status:** In review · **Order:** 17 · **Depends on:** S010, S011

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

## Notes on the result

- LARP opens `https://`, `http://`, and `mailto:` without parameters, because those could attach files. Links
  to files are only shown: opening one could start a program.
- Links open with `xdg-open`, which has to be installed. It gets the address as one argument. `xdg-open` itself
  is a shell script, but it does not run the address as a command either.
- An address may only contain the signs that the standard for addresses allows. Others end it, so no letter of
  another alphabet can pass for a Latin one.
- A click only opens the target that was on display before the click.
- On a link, Ctrl+click belongs to LARP even if the program uses the mouse. Everywhere else the program gets it.
- KWin 6.8 brings a window to the front if it asks for attention in the usual way. LARP asks in a way that only
  marks it. Compositors other than KWin were not tried and may ignore that.
- Also added, because editors use it at their start and end: putting the title aside and taking it back.
