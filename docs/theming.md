# Theme values

Every value that decides how LARP looks. A theme is a file `themes/NAME.toml` in LARP's
[settings folder](settings.md); `theme = "NAME"` in the settings chooses it. It only has to name what is
different from `larp-dark`. Saving a theme changes open windows at once.

Colours are written `"#rrggbb"`. Sizes are whole logical pixels, which grow with the scale of the display.

| Value | Element | `larp-dark` | `larp-light` |
|---|---|---|---|
| `name` | the name for people who read the file; it has no effect | – | – |
| `colors.foreground` | text without a colour of its own | `#d5d9e3` | `#2b303b` |
| `colors.bold` | bold text without a colour of its own; without a value like `colors.foreground` | `#d5d9e3` | `#2b303b` |
| `colors.background` | background without a colour of its own, and the margin around the text | `#16181d` | `#fafbfc` |
| `ansi.black` | colour 0 of the terminal | `#23262e` | `#2b303b` |
| `ansi.red` | colour 1 of the terminal | `#e8697a` | `#c4314b` |
| `ansi.green` | colour 2 of the terminal | `#86c779` | `#3a7d2c` |
| `ansi.yellow` | colour 3 of the terminal | `#e3b866` | `#946200` |
| `ansi.blue` | colour 4 of the terminal | `#6ea3f7` | `#2563c9` |
| `ansi.magenta` | colour 5 of the terminal | `#b98af0` | `#8640c4` |
| `ansi.cyan` | colour 6 of the terminal | `#5cc5c9` | `#10777c` |
| `ansi.white` | colour 7 of the terminal | `#b9bfcc` | `#c4c9d4` |
| `ansi.bright_black` | colour 8 of the terminal | `#4d5361` | `#6b7280` |
| `ansi.bright_red` | colour 9 of the terminal | `#f58a98` | `#d94862` |
| `ansi.bright_green` | colour 10 of the terminal | `#a3dc96` | `#4c9a3b` |
| `ansi.bright_yellow` | colour 11 of the terminal | `#f2cd85` | `#b07908` |
| `ansi.bright_blue` | colour 12 of the terminal | `#93bcff` | `#3b7de6` |
| `ansi.bright_magenta` | colour 13 of the terminal | `#cfa9fb` | `#9d5ad9` |
| `ansi.bright_cyan` | colour 14 of the terminal | `#83dadd` | `#1f9297` |
| `ansi.bright_white` | colour 15 of the terminal | `#f0f2f7` | `#e4e7ec` |
| `cursor.color` | the cursor | `#6ea3f7` | `#2563c9` |
| `cursor.text` | the character under a block cursor; without a value like `colors.background` | `#16181d` | `#fafbfc` |
| `cursor.thickness` | the lines of a beam, underline or hollow cursor, 1 to 50 | `2` | `2` |
| `selection.background` | selected text | `#2f4467` | `#cfe0fb` |
| `selection.text` | the letters of selected text; without a value like `colors.foreground` | `#d5d9e3` | `#2b303b` |
| `indicator.color` | the bar at the right edge that shows the place in the history | `#5b6375` | `#9aa3b5` |
| `indicator.width` | width of the bar, 0 to 100 | `4` | `4` |
| `indicator.length` | shortest length of the bar, however long the history is, 1 to 1000 | `24` | `24` |
| `underline.thickness` | all kinds of underlines, 1 to 20, but at most a quarter of the row | `1` | `1` |
| `underline.position` | how far below the letters, in percent of their height, 0 to 100 | `14` | `14` |
| `strike.thickness` | the line through struck text, 1 to 20 | `1` | `1` |
| `strike.position` | how far above the foot of the letters, in percent of their height, 0 to 100 | `32` | `32` |
| `dim.strength` | how much of its colour dim text keeps, in percent | `60` | `60` |
| `frames.thickness` | light and double lines of frames, 1 to 20 | `1` | `1` |
| `frames.heavy_thickness` | heavy lines of frames, 1 to 40 | `3` | `3` |
| `placeholder.thickness` | the frame in place of a character that no font has, 1 to 20. It has the colour of the text | `1` | `1` |
| `placeholder.margin` | space around that frame, 0 to 20 | `1` | `1` |
| `link.color` | the link under the mouse while Ctrl is held, and its line | `#93bcff` | `#2563c9` |
| `link.underline` | its line: `"none"`, `"single"`, `"double"`, `"curly"`, `"dotted"` or `"dashed"`. Thickness and place are those of `underline` | `"single"` | `"single"` |
| `link.target_background` | the box that shows where the link leads to | `#2c3444` | `#dfe5ef` |
| `link.target_text` | its letters | `#e6e9f0` | `#2b303b` |
| `bell.color` | the flash for the bell, if `bell.flash` is on in the settings | `#d5d9e3` | `#2b303b` |
| `bell.strength` | how much of the window the flash covers, in percent | `20` | `20` |
| `bell.duration` | how long it lasts, 20 to 1000 milliseconds | `120` | `120` |
| `notice.background` | messages of LARP at the lower edge of the window | `#4a3b16` | `#fbe6a9` |
| `notice.text` | their letters | `#f6e7bd` | `#3b2f0b` |
| `question.background` | the question before several lines are pasted | `#57272c` | `#f9d3d6` |
| `question.text` | its letters | `#fbd9dc` | `#4a1218` |
| `window.padding` | space between the text and the edge of the window, 0 to 200 | `8` | `8` |

Colours 16 to 255 are the same in every terminal and not part of a theme. Programs can change all colours for
their own window until they reset them; your files stay as they are.

Example:

```toml
name = "Example"

[colors]
foreground = "#cdd6f4"
background = "#1e1e2e"

[ansi]
red = "#f38ba8"
bright_red = "#f5a3b7"

[cursor]
color = "#f5e0dc"
```

## For developers

A new value is one line in `theme_from` in `core/theme.blood`, a field in `Theme`, and a row in the table
above. A test compares this table with the code, and another one refuses colours in drawing code.
