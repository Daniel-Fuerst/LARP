# Settings

LARP works without any file. To change something, create `$XDG_CONFIG_HOME/larp/larp.toml`, usually
`~/.config/larp/larp.toml`. How LARP looks is up to a [theme](theming.md).

| Setting | Meaning | Default |
|---|---|---|
| `theme` | `larp-dark`, `larp-light`, `larp-blood`, or the name of your own theme | `"larp-dark"` |
| `shell` | the program for a new window | the shell of your user account |
| `font.family` | any name fontconfig understands; if no such font is installed, a message says which one is used instead | `"monospace"` |
| `font.size` | in points, from 4 to 200 | `11` |
| `cursor.shape` | `"block"`, `"beam"`, `"underline"` or `"hollow"`; programs can choose another for themselves | `"block"` |
| `cursor.unfocused` | the shape while another window has the focus | `"hollow"` |
| `cursor.blink` | whether the cursor blinks | `false` |
| `cursor.blink_interval` | milliseconds it is visible, and then not, from 100 to 10000 | `500` |
| `cursor.blink_time` | seconds without a key press after which it stops blinking, from 1 to 3600 | `10` |
| `pointer.shape` | the mouse pointer over text: `"text"` (an I-beam), `"arrow"` or `"crosshair"` | `"text"` |
| `pointer.hide_while_typing` | hide the pointer until the mouse moves | `false` |
| `paste.confirm_lines` | ask before pasting several lines into a program that would run them at once | `true` |
| `bell.flash` | the window flashes briefly when a program rings the bell, at most once until the bell was silent for a second. Without focus the window asks for attention in any case | `false` |
| `clipboard.programs_may_set` | programs can put text into the clipboard (OSC 52), for example over SSH; they can never read it | `false` |
| `scrollback.lines` | rows that are kept above the screen, from 0 to 1000000 | `10000` |

```toml
theme = "mine"

[font]
family = "Hack"
size = 12

[scrollback]
lines = 50000
```

## Changes and mistakes

- LARP notices when you save. The theme, the font and its size, the cursor, the pointer, the bell, pasting and the clipboard apply
  to open windows at once; the other settings apply to new windows.
- If the folder `larp` did not exist when a window was opened, that window does not notice it.
- A wrong value leaves the default, an unknown name is ignored, and a file that is not valid TOML is not used at
  all. LARP says in the window and on standard error which file and line is wrong. The next key press hides the
  message.
- LARP reads tables, texts in quotes, numbers, `true` and `false`, and lists of texts (ADR 0005).
- Full memory for `scrollback.lines` is about 8 bytes for each cell: 10,000 lines of 100 columns take 8 MB.
