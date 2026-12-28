# Supported sequences

What LARP understands today, and the test that covers it. Where behaviour is unclear, xterm is the
reference (ADR 0004). Everything not listed is recognised, skipped and has no effect. All tests are in
`core/`; their names start with the story ID.

`ESC` is byte 0x1b, `CSI` is `ESC [`, `n` is a number. A number that is left out or zero counts as 1,
unless a default is given.

## Control characters

| Input | Effect | Test |
|---|---|---|
| BEL (0x07) | the bell: the window asks for attention, or flashes | S016 the bell is heard once by the terminal |
| BS (0x08) | one column left | S001 backspace stops at the edge |
| HT (0x09) | next tab stop | S001 tabs |
| LF, VT, FF (0x0a to 0x0c) | next row, scrolls at the bottom | S001 text with line breaks |
| CR (0x0d) | first column | S001 text with line breaks |
| SO, SI (0x0e, 0x0f) | use character set G1, G0 | S001 line drawing characters |
| CAN, SUB (0x18, 0x1a) | drop the sequence that was begun | S001 parser starts over when a sequence is cut off |

## Escape sequences

| Input | Name | Effect | Test |
|---|---|---|---|
| `ESC 7`, `ESC 8` | DECSC, DECRC | save and restore cursor, style, origin mode, character sets | S001 save and restore the cursor |
| `ESC D`, `ESC E`, `ESC M` | IND, NEL, RI | next row, start of next row, previous row; scroll at the edge | S001 index, reverse index and next line |
| `ESC H` | HTS | set a tab stop | S001 tabs |
| `ESC c` | RIS | full reset | S001 full reset |
| `ESC ( 0`, `ESC ( B` | SCS | G0 is line drawing or ASCII; `)` for G1 | S001 line drawing characters |
| `ESC # 8` | DECALN | fill the screen with `E` | S001 alignment pattern |

## Control sequences

| Input | Name | Effect | Test |
|---|---|---|---|
| `CSI n A`, `B` | CUU, CUD | up, down, limited by the scroll region | S001 the region limits relative movement |
| `CSI n C`, `D`, `a`, `e` | CUF, CUB, HPR, VPR | right, left, right, down | S001 relative movement stops at the edges |
| `CSI n E`, `F` | CNL, CPL | start of a following or previous row | S001 relative movement stops at the edges |
| `CSI n G`, `` ` ``, `d` | CHA, HPA, VPA | column, column, row | S001 absolute positions |
| `CSI n ; n H`, `f` | CUP, HVP | row and column | S001 absolute positions |
| `CSI n I`, `Z` | CHT, CBT | tab stops forward, backward | S001 tabs |
| `CSI n g` | TBC | 0 (default) removes this tab stop, 3 all | S001 tabs |
| `CSI n J` | ED | erase 0 (default) to the end, 1 from the start, 2 everything | S001 erase in display |
| `CSI 3 J` | ED | empty the history, keep the screen | S007 a program can empty the history |
| `CSI n K` | EL | the same for the row | S001 erase in line |
| `CSI n X`, `@`, `P` | ECH, ICH, DCH | erase, insert, delete characters | S001 erase, insert and delete characters |
| `CSI n L`, `M` | IL, DL | insert, delete lines | S001 insert and delete lines |
| `CSI n S`, `T` | SU, SD | scroll up, down | S001 scrolling stays inside the region |
| `CSI n b` | REP | repeat the last character, at most one screen full | S001 repeat the last character |
| `CSI n ; n r` | DECSTBM | scroll region, at least two rows | S001 scrolling stays inside the region |
| `CSI 22 t`, `CSI 23 t` | XTWINOPS | put the title aside, take it back; at most 10. No other window operation is supported, and none is ever answered | S016 a program puts the title aside and takes it back |
| `CSI s`, `CSI u` | SCOSC, SCORC | like `ESC 7` and `ESC 8` | S001 save and restore the cursor |
| `CSI n SP q` | DECSCUSR | cursor shape: 0 the user's, 1 and 2 block, 3 and 4 underline, 5 and 6 beam; odd ones blink. Leaving the alternate screen restores the earlier one | S009 a program chooses the shape and gives it back |
| `CSI ! p` | DECSTR | soft reset, keeps the text | S001 soft reset keeps the text |
| `CSI ... m` | SGR | see below | S001 text attributes |

## Commands (OSC)

`ESC ]`, a number, text, and the bell or `ESC \` at the end. A command longer than 4,096 bytes is dropped;
for `52`, once the user allowed it, 1,400,000.

| Input | Effect | Test |
|---|---|---|
| `0;TITLE`, `2;TITLE` | the title of the window: at most 256 characters, without control characters, invisible ones and those that turn the direction. Empty means `LARP` | S016 a program sets the title, without control characters and limited |
| `8;PARAMETERS;ADDRESS` | the following text is a link, until `8;;`. The address has at most 2,048 signs, only those allowed in addresses. The parameters have no effect | S016 a program sets links with a text of their own |
| `4;N;COLOUR` | set colour `N` of 256, also several pairs | S008 programs change colours for this terminal |
| `10;COLOUR`, `11`, `12` | set the colour of the text, the background, the cursor; more values go to the next ones | S008 programs change colours for this terminal |
| `?` instead of a colour | answer with the colour as `rgb:RRRR/GGGG/BBBB` | S008 programs can ask for colours |
| `52;c;BASE64`, `52;p;BASE64` | put a text into the clipboard, or into the one for the middle button. Only if `clipboard.programs_may_set` is on; `?` never gets an answer | S011 a program sets the clipboard only if that is allowed and never reads it |
| `104`, `104;N`, `110`, `111`, `112` | back to the colours of the theme; `ESC c` does that too | S008 programs change colours for this terminal |

`COLOUR` is `rgb:R/G/B` with one to four hexadecimal digits each, or `#RGB` with one to four digits each. Names
such as `red` are not supported.

## Colours and attributes (SGR)

| Code | Effect | Test |
|---|---|---|
| 0 | everything off | S001 text attributes |
| 1, 2, 3, 5 or 6, 7, 8, 9 | bold, dim, italic, blink, inverse, hidden, struck through | S001 text attributes |
| 22, 23, 25, 27, 28, 29 | the same off; 22 for bold and dim | S001 text attributes |
| 4, 21, 24 | underline, double underline, off | S001 kinds of underline |
| `4:0` to `4:5` | off, single, double, curly, dotted, dashed | S001 kinds of underline |
| 30–37, 90–97, 39 | foreground: colours 0–7, 8–15, default | S001 the 16 colours |
| 40–47, 100–107, 49 | background | S001 the 16 colours |
| `38;5;N`, `38;2;R;G;B` | foreground from 256 colours or as true colour; 48 background, 58 underline | S001 256 colours and true colour |
| `38:5:N`, `38:2:R:G:B`, `38:2::R:G:B` | the same with colons | S001 256 colours and true colour |
| 59 | underline in the colour of the text | S001 256 colours and true colour |

The attributes are stored with every cell. S003 and S013 draw them.

## Modes

`CSI n h` switches on, `CSI n l` off; with `?` for the private ones.

| Mode | Name | Effect | Test |
|---|---|---|---|
| 4 | IRM | printing moves the rest of the row | S001 insert mode moves the rest of the line |
| 20 | LNM | line feed includes a carriage return | S001 line feed can include a carriage return |
| ? 1 | DECCKM | cursor keys, Home and End start with `ESC O` instead of `ESC [` | S004 a program can ask for other cursor keys |
| ? 6 | DECOM | positions count from the scroll region | S001 positions can count from the region |
| ? 7 | DECAWM | wrap at the right edge, on at the start | S001 wrapping can be switched off |
| ? 25 | DECTCEM | show the cursor | S001 the cursor can be hidden |
| ? 47, ? 1047 | | alternate screen; 1047 clears it when leaving | S001 older ways to the alternate screen |
| ? 1048 | | save and restore the cursor | S001 older ways to the alternate screen |
| ? 1049 | | save the cursor and show an empty alternate screen, or undo both | S001 the alternate screen gives back content and cursor |
| ? 1000, ? 1002, ? 1003 | | report buttons and wheel; also dragging; also all movements. Switching one off ends all | S012 a program receives only what it asked for |
| ? 1004 | | report the focus: `CSI I` and `CSI O` | S012 the focus is only reported on request |
| ? 1006 | | report the mouse as `CSI < code ; column ; row M`, with `m` for letting go | S012 buttons, wheel and movements in the long format |
| ? 2004 | | pasted text arrives between `CSI 200 ~` and `CSI 201 ~` | S011 pasted text is marked if the program asked for it |

## Questions and answers

A reply consists only of fixed text and numbers that LARP worked out (S018 no output makes the terminal
repeat text of a program). At most 4 KB of replies wait at a time; further questions get none.

| Input | Name | Reply | Test |
|---|---|---|---|
| `CSI c`, `CSI 0 c` | DA | `CSI ? 62 ; 22 c`: VT220 with colours | S018 a program learns what the terminal is and that it works |
| `CSI 5 n` | DSR | `CSI 0 n`: everything works | S018 a program learns what the terminal is and that it works |
| `CSI 6 n` | CPR | `CSI row ; column R` | S018 a program learns where the cursor is |

## Keys

What a program receives, as from xterm (`core/keys.blood`). `m` is 1 plus 1 for Shift, 2 for Alt and 4 for
Ctrl.

| Key | Alone | With modifiers | Test |
|---|---|---|---|
| Characters | UTF-8 | Ctrl: control character; Alt: `ESC` in front | S004 Ctrl sends control characters |
| Up, Down, Right, Left, Home, End | `CSI A`, `B`, `C`, `D`, `H`, `F`; see mode ? 1 | `CSI 1 ; m A` | S004 special keys send what xterm sends |
| Insert, Delete, Page Up, Page Down | `CSI 2 ~`, `3 ~`, `5 ~`, `6 ~` | `CSI 2 ; m ~` | S004 special keys send what xterm sends |
| F1 to F4 | `ESC O P` to `ESC O S` | `CSI 1 ; m P` | S004 function keys send what xterm sends |
| F5 to F12 | `CSI 15 ~`, `17 ~` to `21 ~`, `23 ~`, `24 ~` | `CSI 15 ; m ~` | S004 function keys send what xterm sends |
| Enter, Escape | CR, `ESC` | Alt: `ESC` in front | S004 special keys send what xterm sends |
| Tab | HT | Shift: `CSI Z`; Alt: `ESC` in front | S004 special keys send what xterm sends |
| Backspace | DEL (0x7f) | Ctrl: BS (0x08); Alt: `ESC` in front | S004 special keys send what xterm sends |

## Rules for all sequences

- **UTF-8 only.** Each invalid part becomes one U+FFFD (S001 parser replaces invalid UTF-8).
- **C1 characters** U+0080 to U+009F act like their escape sequences, as in xterm. The single bytes 0x80
  to 0x9f are invalid UTF-8 and do not (S001 parser takes C1 characters like their escape sequences).
- **Limits:** 32 numbers per sequence, further ones are dropped; numbers end at 65535 (S001 parser limits
  numbers and their count).
- **Strings** (unknown `ESC ]` commands, `ESC P`, `ESC X`, `ESC ^`, `ESC _`) are skipped up to their end and not stored
  (S001 parser skips strings up to their end).
- **Erased cells** take the current background colour (S001 erased cells take the background colour).

## Known gaps

- xterm was not available for a direct comparison. The expected results come from knowledge of its
  behaviour, not from running it. `vttest` was not available either. [S017](stories/017-compatibility-gate.md)
  says what was checked instead.
- Other questions, such as `CSI > c`, get no answer, see [unrefined.md](stories/unrefined.md).
- Characters without width, such as combining accents, join the character before the cursor. So do skin
  tones, the second letter of a flag, and an emoji after a joiner (S014). Without a character before the
  cursor they are left out.
- `CSI ? 12 h` and `l` (blinking) have no effect. Many programs send them without being asked, which would
  overrule the user's setting.
- The mouse formats 1005 and 1015 and the mode 9 are not supported, see S012.
- Application keypad mode (`ESC =`, `ESC >`, `CSI ? 66 h`) has no effect: the keypad sends what is printed
  on its keys.
