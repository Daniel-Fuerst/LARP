# LARP

A fast terminal emulator for Linux on Wayland, written in [Blood](https://github.com/anomalyco/blood).
Goals and constraints are in [docs/brief.md](docs/brief.md), the plan in
[docs/stories/README.md](docs/stories/README.md).

**State:** LARP opens a window with your shell in it, and you can type, resize it, scroll back, select, copy
and paste ([supported sequences](docs/sequences.md), [keys and mouse](docs/keys.md)).

Colours, font and more are set in text files, see [settings](docs/settings.md) and
[theme values](docs/theming.md).

## Requirements

- Linux on x86-64 with AVX2 (Blood's default target)
- Blood 0.0.25, the version pinned in `workspace.blood`
- Clang 16 or newer, which Blood uses to build
- Git
- `wayland-client`, `xkbcommon`, FreeType 2 and fontconfig, with the headers of `wayland-client`
- For the tests of the window: `kwin_wayland` and `kscreen-doctor` from KDE. They run without a display
  and do not touch your desktop. kitty and Konsole are measured for comparison if they are installed.

## Build and run

```sh
blood build larp.app.main -o larp
./larp                # your shell
./larp -e htop        # another program, with its arguments
```

There is nothing to install yet beyond copying `larp` to a folder in your `PATH`.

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
