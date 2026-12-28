# S017: Everyday programs work correctly

- **Status:** Standing gate · **Order:** outside the order, checked from S004 on

This is not a one-off story. Its scenarios are extended whenever a story adds terminal behaviour, and
checked again before that story is ready for review.

## Story

As a user, I want the programs I use every day to work without surprises.

## Acceptance scenarios

**Scenario: everyday programs**
- Given bash, zsh, fish, vim, less, htop, tmux, git and man
- When I use their usual functions, resize the window and leave them
- Then the screen is correct at every step and nothing is left behind

**Scenario: recorded sessions**
- Given recorded output of these programs
- When it is replayed in the tests
- Then the final screen matches the stored one

**Scenario: screen functions of S001**
- When these programs use the alternate screen, scroll regions, line drawing, wide characters, colours or
  the background colour for erasing
- Then the screen looks the same as in xterm, and leaving them restores the earlier content and cursor

**Scenario: vttest**
- When the parts of `vttest` that apply are run
- Then the results are listed in `docs/sequences.md`, with a reason for every deviation

**Scenario: hostile output**
- When LARP prints random files and known malicious sequences
- Then it keeps working, runs nothing and types nothing into the shell

**Scenario: over SSH**
- When I connect to another machine
- Then colours, keys and full-screen programs work there without installing anything

## How it is checked

- `measure/recordings/` holds one session per program: the keys and window sizes, the recorded output, and the
  screen after every step with cursor, text and styles. The test `S017 recorded programs give the stored screens`
  replays them whole, in pieces of 7 bytes and byte by byte.
- A new or changed session is recorded with
  `blood run --release larp.measure.main -- record measure/recordings/NAME`. Look at the screens before you
  store them, because the test only notices changes. Sessions run with an empty environment, so nothing
  personal gets into the repository.
- `app/hostile_tests.blood` prints random bytes and known attacks into a real window and reads what LARP sends
  back. `core/fuzz_tests.blood` does the same without a window.

## State after S016

| Scenario | Result |
|---|---|
| everyday programs, recorded sessions | bash 5.3, nvim 0.13, less, htop, git and man: 74 steps, among them resizing and leaving |
| screen functions of S001 | alternate screen, scroll regions, wide characters and colours appear in the recordings; the text of every step is the same as in the terminal inside nvim, which is another implementation (libvterm). Colours and lines were compared by eye |
| hostile output | passes: LARP keeps working, starts nothing, and no answer has a word of the attack or ends a line |
| over SSH | **only imitated**: 10 steps with nothing but `TERM` and a second terminal in between. No real connection was tried |
| vttest | **not checked**, not installed |
| zsh, fish, tmux, vim | **not checked**, not installed |
| comparison with xterm | **not checked**, not installed |
