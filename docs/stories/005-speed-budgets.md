# S005: Startup and typing speed are checked automatically

- **Status:** In review · **Order:** 6 · **Depends on:** S004

## Story

As the owner, I want LARP's speed measured from now on, so that no later feature makes it slower unnoticed.

## Acceptance scenarios

**Scenario: startup**
- When LARP is started repeatedly with files already in memory
- Then the first frame is visible after 15 ms (goal) and never later than 30 ms (limit), measured from
  process start on the reference PC

**Scenario: startup without the font cache**
- Given the first start ever
- Then the measured time is reported separately

**Scenario: key press to frame**
- When a key is pressed and the shell echoes it
- Then LARP's own time for sending the key, reading the echo and drawing the row is under 2 ms

**Scenario: full screen**
- When the whole screen changes on a 1920x1080 display
- Then a frame takes less than 6 ms

**Scenario: idle**
- Given an idle window with a cursor that does not blink
- Then LARP does not wake up at all for 10 seconds

**Scenario: memory**
- Given a new window of the usual size with an empty history
- Then it uses at most 15 MB of private memory, or the check fails
- And what the history takes on top is reported without a limit

**Scenario: no allocations**
- Given a warmed-up window
- When text is typed and scrolled
- Then no memory is allocated

**Scenario: comparison**
- Then the report shows startup of kitty and Konsole, measured the same way, without failing on them

## Tests

- The measurements are part of the benchmark script from S000.

## Notes

- The reference PC is the owner's (i5-13600K, two 1920x1080 displays at 165 Hz). It is fast, so the report
  also contains a run at a limited CPU frequency, if the system allows it.
- Sets the memory budget from measurements and enters it in the brief after the owner agrees.
- Results and what they mean: `docs/benchmarks.md`. The frequency cannot be limited without root, so the
  second run uses the efficiency cores of the reference PC.
- **Open for the owner:** on an idle PC in the power profile "balanced" the clock is so low that a
  completely new frame took 9 ms, above the limit of 6 ms, and a start 15 to 18 ms. The check keeps the clock
  up, see `docs/benchmarks.md`. If the limits shall hold at the lowest clock too, that is a story of its own.
- **Memory budget:** at most 15 MB of private memory for a new window. The owner set this on 2026-12-28; it is
  in the brief, and the check fails above it. What the scrollback takes on top is reported without a limit.
