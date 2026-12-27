# S002: A shell runs on our own pseudo-terminal

- **Status:** In review · **Order:** 3 · **Depends on:** S000

## Story

As a user, I want LARP to start my shell in a real terminal session, so that programs behave as usual.

## Acceptance scenarios

**Scenario: start the shell**
- Given `$SHELL`, or the shell from the user database if it is not set
- When LARP starts it
- Then it runs in its own session with the terminal as its controlling terminal
- And `stty size` reports the size LARP gave it, and `TERM` and `COLORTERM` are set as in ADR 0004

**Scenario: a command instead of a shell**
- When I run `larp -e htop`
- Then `htop` runs instead of the shell

**Scenario: job control**
- When a program runs in the foreground and the interrupt character is sent
- Then only that program is interrupted

**Scenario: the shell ends**
- When the shell exits
- Then LARP notices it, reads the remaining output and leaves no zombie process behind

**Scenario: the shell cannot be started**
- Given a shell path that does not exist
- Then there is a clear error message and nothing hangs

**Scenario: nothing leaks into the shell**
- Then the shell inherits no open files and no changed signal handling from LARP

## Tests

- Platform tests with real processes and short time limits.
- Benchmark: time to start the shell.

## Notes

- `main` passes the output on to standard output until S003 brings the window.
- No C file was needed. Blood wants `main` to open `std.Unsafe` for `platform`; the layer check makes sure
  that `app` does nothing else with it.
- Nothing here is drawn, so there are no theme values.
