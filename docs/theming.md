# Theme values

Every value that decides how LARP looks. Colours are written `#rrggbb`; sizes are logical pixels, which
grow with the scale of the display. Until S008 reads theme files, the values of the built-in `larp-dark`
in `core/theme.blood` are used.

| Value | Element | `larp-dark` |
|---|---|---|
| `colors.foreground` | text without a colour of its own | `#d5d9e3` |
| `colors.background` | background without a colour of its own, and the margin around the text | `#16181d` |
| `ansi.*` | the 16 terminal colours | see `core/theme.blood` |
| `cursor.color` | the cursor | `#6ea3f7` |
| `cursor.text` | the character under a block cursor | `#16181d` |
| `window.padding` | space between the text and the edge of the window | `8` |

Colours 16 to 255 are the same in every terminal and not part of a theme.
