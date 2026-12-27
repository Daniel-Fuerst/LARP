# S018: Programs get answers to their questions

- **Status:** In review · **Order:** 5a, directly after S004 · **Depends on:** S004

## Reason

Found during S001: programs such as vim, tmux and fish ask the terminal what it is and where the cursor
is. ADR 0002 plans reply bytes from `core`, but no story covered them. Without an answer some programs wait
until a timeout. The owner agreed on 2026-12-27 to build this directly after S004, because S017 checks such
programs.

## Story

As a user, I want programs that ask the terminal a question to get an answer, so that they start without
delay and draw correctly.

## Acceptance scenarios

**Scenario: what the terminal is**
- When a program sends `CSI c` or `CSI 0 c`
- Then it receives `CSI ? 62 ; 22 c`: a VT220 with colours

**Scenario: status**
- When a program sends `CSI 5 n`
- Then it receives `CSI 0 n`: everything works

**Scenario: cursor position**
- When a program sends `CSI 6 n`
- Then it receives `CSI row ; column R`, counted from 1, and from the scroll region in origin mode

**Scenario: no text of a program comes back**
- Given any output, such as a file from the internet
- Then a reply consists only of fixed text and of numbers LARP worked out itself (brief, section 8)

**Scenario: very many questions**
- Given a file that consists of questions
- Then the memory for replies stays limited and LARP stays responsive

## Tests

- Core: each question and its reply; random output gives only replies of these three forms.
- App: a program on the real pseudo-terminal asks and reads the answer.
