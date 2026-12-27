# S011: Select, copy and paste

- **Status:** In review · **Order:** 12 · **Depends on:** S007, S010

## Story

As a user, I want to select text with the mouse and copy and paste it safely.

## Acceptance scenarios

**Scenario: selecting**
- When I drag, double-click or triple-click
- Then characters, a word or a line are selected and highlighted; dragging past the edge scrolls

**Scenario: copying**
- When I press Ctrl+Shift+C
- Then the text is in the clipboard; lines wrapped by the terminal are joined, trailing spaces removed

**Scenario: middle click**
- When I select text and middle-click, here or in another program
- Then the selected text is pasted, as usual on Linux

**Scenario: pasting**
- When I press Ctrl+Shift+V
- Then the text is sent, marked as pasted if the program supports that, and cannot end that mark early

**Scenario: several lines**
- Given a program that does not support marked pasting
- When I paste several lines
- Then LARP shows them and asks first; the question can be switched off

**Scenario: output during a selection**
- When new output changes the selected text, the selection is removed; otherwise it stays on its text

**Scenario: a program sets the clipboard**
- Then this works only if I allowed it in the settings; reading the clipboard is never possible

**Scenario: large or slow clipboard**
- When another program sends its clipboard slowly
- Then LARP stays responsive

## Tests

- Core: selection, text extraction, cleaning of pasted text (also fuzzed). Platform: clipboard transfer.

## Notes

- The question is a new visible element with its own theme values.
- Escape and Enter answer the question. Other keys do nothing meanwhile and do not reach the program.
- Pasted text loses all control characters except Tab and line breaks, with or without marks.
- A text of more than 1,000,000 bytes is not pasted, and LARP says so.
- Another size of the window or a change to the other screen removes the selection.
- As usual on Wayland, a copied text is gone when its window closes, unless the desktop keeps clipboards.
