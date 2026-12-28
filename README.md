# LARP

<img src="assets/logo.svg" alt="The logo of LARP" width="128">

A fast terminal emulator for Linux on Wayland, written in [Blood](https://github.com/anomalyco/blood).
Goals and constraints are in [docs/brief.md](docs/brief.md), the plan in
[docs/stories/README.md](docs/stories/README.md).

**State:** all stories up to S020 are built and wait for review. LARP runs your shell and full-screen programs,
scrolls back, selects, copies and pastes, zooms, opens links and shows emoji and wide characters
([supported sequences](docs/sequences.md), [keys and mouse](docs/keys.md)). What was not checked yet is in
[S017](docs/stories/017-compatibility-gate.md).

Colours, font and more are set in text files, see [settings](docs/settings.md) and
[theme values](docs/theming.md).

## Requirements

- Linux on x86-64 with AVX2 (Blood's default target)
- Blood 0.0.25, the version pinned in `workspace.blood`
- Clang 16 or newer, which Blood uses to build
- Git
- `wayland-client`, `xkbcommon`, FreeType 2 and fontconfig, with the headers of `wayland-client`
- `xdg-open` to open links
- For the tests of the window: `kwin_wayland` and `kscreen-doctor` from KDE. They run without a display
  and do not touch your desktop. kitty and Konsole are measured for comparison if they are installed.

## Build and run

```sh
blood build larp.app.main -o larp
./larp                # your shell
./larp -e htop        # another program, with its arguments
```

## Install

For your user only, from the folder of the project. `~/.local/bin` has to be in your `PATH`.

```sh
install -Dm755 larp ~/.local/bin/larp
install -Dm644 assets/larp.desktop ~/.local/share/applications/larp.desktop
install -Dm644 assets/logo.svg ~/.local/share/icons/hicolor/scalable/apps/larp.svg
```

The last two let the desktop show the logo for the window and list LARP in the menu of programs. KDE may
need `kbuildsycoca6` or a new login to notice them.

## Test

```sh
blood check && blood lint
blood test
```

Before a change is handed over, run everything at once, including the tests of the tools and the
comparison of all benchmarks with `main`:

```sh
cd tools && blood run larp.tools.main -- check
```

It exits with 0 only if everything passed. How benchmarks work is in
[docs/benchmarks.md](docs/benchmarks.md), how the code is organised in
[docs/architecture.md](docs/architecture.md).
