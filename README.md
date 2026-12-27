# LARP

A fast terminal emulator for Linux on Wayland, written in [Blood](https://github.com/anomalyco/blood).
Goals and constraints are in [docs/brief.md](docs/brief.md), the plan in
[docs/stories/README.md](docs/stories/README.md).

**State:** the terminal core understands the output of programs
([supported sequences](docs/sequences.md)), and a shell runs on LARP's own pseudo-terminal. There is no
window yet: the output of the shell goes to the terminal LARP was started from.

## Requirements

- Linux on x86-64 with AVX2 (Blood's default target)
- Blood 0.0.25, the version pinned in `workspace.blood`
- Clang 16 or newer, which Blood uses to build
- Git

The Wayland and font libraries named in the brief are not needed yet; the stories that use them add them
here.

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
