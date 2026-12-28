# S020: The desktop shows the logo of LARP

- **Status:** In review · **Order:** 19 · **Depends on:** S003

## Reason

The owner asked on 2026-12-28 for a logo and for LARP to show it. The desktop file and the icon were a loose
idea in `unrefined.md` until then. An Arch package stays there.

## Story

As a user, I want to recognise LARP by its logo in the title bar, the task bar and the menu of programs.

## Acceptance scenarios

**Scenario: the logo of a window**
- Given the desktop entry and the logo are installed as the README describes
- When I open LARP
- Then the desktop shows the logo wherever it shows the icon of a window

**Scenario: the menu of programs**
- Given the same, and `larp` in the `PATH`
- Then the menu lists LARP with its logo and starts it

## Tests

- App: the window, the desktop entry and the README use the same name.

## Notes

- On Wayland a window names its program, and the desktop finds the entry and the icon by that name. LARP
  already did this (`larp`, since S003), so nothing changes in the program, its startup or its memory.
- Handing over the picture itself (`xdg-toplevel-icon-v1`) would work without installing anything, but costs
  time and memory in every window, and not every compositor has it.
- The logo is a picture for the desktop. LARP does not draw it, so it has no theme values.
