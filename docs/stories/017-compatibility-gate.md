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
