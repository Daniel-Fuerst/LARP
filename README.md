<div align="center">

<img src="assets/logo.svg" alt="The logo of LARP: a prompt with a bloody sword through it" width="160">

# LARP

**A fast terminal emulator for Linux on Wayland, written from scratch in [Blood](https://blood-lang.org).**

[![Licence: MIT](https://img.shields.io/badge/licence-MIT-ff3b41)](LICENSE)
[![Platform: Linux, Wayland](https://img.shields.io/badge/platform-Linux%20%C2%B7%20Wayland-6b1a22)](#requirements)
[![Written in Blood 0.0.25](https://img.shields.io/badge/written%20in-Blood%200.0.25-a30d25)](https://github.com/anomalyco/blood)

[Features](#features) ·
[Performance](#performance) ·
[Install](#install) ·
[Configure](#configure) ·
[Documentation](#documentation) ·
[Contribute](CONTRIBUTING.md)

<img src="assets/screenshot-dark.png" alt="A LARP window with coloured output, text styles, wide characters and emoji" width="820">

</div>

> [!WARNING]
> Okay, let me be honest here: this project should not be taken seriously. It's just a test to try out the
> Blood language, which many have said is good for agents. Every line is written by AI, and even the logo is.
> Unlike with my other AI-built projects, I haven't really looked over the code and only made the general
> decisions myself. Take this as a test, not a real app.

LARP opens in a few milliseconds, does the basics completely and looks the way you want. The parser, the
screen, the history and the pseudo-terminal are its own code, with no terminal library underneath.

## Features

- **Instant.** The first frame is there in about 5 ms, and an idle window never wakes the processor.
- **Real programs.** Recorded sessions of bash, Neovim, less, htop, git and man are replayed in the tests.
- **Every style.** True colour, bold, italic, five kinds of underlines, and line drawing without gaps.
- **Wide characters and emoji**, in colour, with fallback fonts found in the background.
- **Themes in plain text.** Three are built in, every visible element has its own values, and a saved change
  shows in open windows at once.
- **Four cursors:** block, beam, underline and hollow.
- **Scrollback that reflows** when the window or the text size changes.
- **Selection, both clipboards and mouse support**, also inside full-screen programs.
- **Links** open with Ctrl+click, and show where they lead first.
- **Careful with untrusted output.** Programs can never read the clipboard, and pasting several lines into a
  program that would run them asks first.

### Built-in themes

| `larp-dark` | `larp-light` | `larp-blood` |
|:---:|:---:|:---:|
| <img src="assets/screenshot-dark.png" alt="The theme larp-dark"> | <img src="assets/screenshot-light.png" alt="The theme larp-light"> | <img src="assets/screenshot-blood.png" alt="The theme larp-blood"> |

## Performance

Speed is a requirement here, not a hope: every value below has a [budget](docs/brief.md), and the project's
check fails when one is exceeded.

| | Start to first frame | Private memory of a new window |
|---|---:|---:|
| **LARP** | **5.2 ms** | **6 MB** |
| Konsole | 74 ms | 26 MB |
| kitty | 93 ms | 72 MB |

| LARP alone | Measured | Limit |
|---|---:|---:|
| Key press to finished frame, own processor time, 99 of 100 | 0.09 ms | 2 ms |
| Frame in which all 10,550 cells are new, 99 of 100 | 4.5 ms | 6 ms |
| Private memory of a new window, the most of three | 8.9 MB | 15 MB |
| Wake-ups of an idle window in 10 seconds | 0 | 0 |

Measured on an i5-13600K with other programs running; results vary between runs. "First frame" is when a program hands its
first picture to the compositor, measured the same way for all three. The method, its limits and more numbers
are in [docs/benchmarks.md](docs/benchmarks.md).

## Install

LARP is built from source.

### Requirements

- Linux on x86-64 with AVX2, and a Wayland desktop
- Blood 0.0.25, the version pinned in `workspace.blood`. [How to install Blood](https://blood-lang.org)
- Clang 16 or newer, which Blood uses to build
- Git
- `wayland-client`, `xkbcommon`, FreeType 2 and fontconfig, with the headers of `wayland-client`
- `xdg-open` to open links

On Arch Linux, everything except Blood comes with:

```sh
sudo pacman -S --needed git clang wayland libxkbcommon freetype2 fontconfig xdg-utils
```

### Build

```sh
git clone https://github.com/Daniel-Fuerst/LARP.git
cd LARP
blood build larp.app.main -o larp
./larp
```

### Add it to your desktop

For your user only. `~/.local/bin` has to be in your `PATH`.

```sh
install -Dm755 larp ~/.local/bin/larp
install -Dm644 assets/larp.desktop ~/.local/share/applications/larp.desktop
install -Dm644 assets/logo.svg ~/.local/share/icons/hicolor/scalable/apps/larp.svg
```

KDE may need `kbuildsycoca6` or a new login to notice the entry and the logo. To uninstall, delete these three
files.

## Use

```sh
larp                # your shell
larp -e htop        # another program, with its arguments
larp --help
```

| Key | Effect |
|---|---|
| <kbd>Ctrl</kbd>+<kbd>Shift</kbd>+<kbd>C</kbd> / <kbd>V</kbd> | copy, paste |
| <kbd>Shift</kbd>+<kbd>Page Up</kbd> / <kbd>Page Down</kbd> | look back in the output, and forward again |
| <kbd>Ctrl</kbd>+<kbd>+</kbd> / <kbd>-</kbd> / <kbd>0</kbd> | larger, smaller, normal text |
| <kbd>Ctrl</kbd>+click | open a link |

The rest is in [keys and mouse](docs/keys.md).

## Configure

LARP needs no configuration. To change something, create `~/.config/larp/larp.toml`:

```toml
theme = "larp-blood"

[font]
family = "Hack"
size = 12

[cursor]
shape = "beam"
blink = true

[scrollback]
lines = 50000
```

Your own theme is a file `~/.config/larp/themes/NAME.toml` that names only what differs from `larp-dark`. All
options are in [settings](docs/settings.md) and [theme values](docs/theming.md).

## Status and roadmap

Good to know before you try it:

- KWin (KDE Plasma) is the only compositor LARP was tested on. LARP draws no title bar itself, so on desktops that do not
  provide one, such as GNOME, the window has none.
- zsh, fish, tmux and Vim, `vttest` and a real SSH connection [were not checked yet](docs/stories/017-compatibility-gate.md).

Planned for later: tabs, splits, search, ligatures, images, input methods, configurable key bindings, X11 and
macOS. Smaller ideas are collected in [unrefined.md](docs/stories/unrefined.md).

## Documentation

| For users | For developers |
|---|---|
| [Settings](docs/settings.md) | [Architecture](docs/architecture.md) |
| [Theme values](docs/theming.md) | [Decisions](docs/adr/) |
| [Keys and mouse](docs/keys.md) | [Benchmarks](docs/benchmarks.md) |
| [Supported sequences](docs/sequences.md) | [Goals and constraints](docs/brief.md), [stories](docs/stories/README.md) |

## Develop

```sh
blood check && blood lint
blood test
```

The tests of the window need `kwin_wayland` and `kscreen-doctor` from KDE. They run without a display and do not touch
your desktop. This runs everything at once, including the tests of the tools and the comparison of all
benchmarks with `main`:

```sh
cd tools && blood run larp.tools.main -- check
```

| Folder | Contains |
|---|---|
| `core/` | the terminal itself, without any system access |
| `render/` | cells to pixels |
| `platform/` | Wayland, fonts, pseudo-terminal, files |
| `app/` | connects them |
| `measure/`, `tools/` | measurements and the check, not part of LARP |

Contributions are welcome. [CONTRIBUTING.md](CONTRIBUTING.md) says how, and [SECURITY.md](SECURITY.md) how to report a
vulnerability.

## Licence

[MIT](LICENSE). The generated Wayland tables in `platform/vendor/` keep the notices of their authors.
