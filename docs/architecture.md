# Architecture

How the code is organised today. The reasons are in the [decisions](adr/).

## Packages

One workspace with four packages (ADR 0002). Dependencies point one way.

| Folder | Package | Contains today | May use |
|---|---|---|---|
| `core/` | `larp.core` | version, reference benchmark | nothing outside itself |
| `render/` | `larp.render` | nothing yet, starts with S003 | `core` |
| `platform/` | `larp.platform` | writing a line to standard output | `core`, the system |
| `app/` | `larp.app` | `main`, layer check | all three, the system only through `platform` |

`main` reports the version through `platform`. It is replaced when S002 and S003 bring the shell and the
window.

## How the layers are enforced

Two checks together:

1. **`blood check`** reads the `caps` in each `package.blood`. With `caps: []`, `core` and `render` cannot
   open any system service themselves.
2. **The layer check** in `app/layers_tests.blood` runs with `blood test`. It covers what `blood check`
   accepts: a function that asks its caller for system access. It reads every file of `core` and
   `render`, tests included, and names file and line of
   - `needs` or `bundle` with a service from `std`, except `std.mem.Arena` and `std.test.Asserts`, which
     stay in memory. Another harmless service has to be added to `is_pure_service` on purpose;
   - `extern service`, `@c_fn`, `@export`, C files and `ffi` in the manifest;
   - `std.Unsafe`;
   - a manifest without `caps: []`.

   It reads words, not types, and ignores comments and text. The rules have their own tests with allowed
   and refused examples in the same file.

## Tools

`tools/` is a separate Blood project, not part of the workspace, so the four layers stay the whole
program and nothing in them can depend on it. It holds one program with two commands, `check` and
`bench`; `README.md` and [benchmarks.md](benchmarks.md) describe them. `compare.blood` decides,
`main.blood` runs other programs. Its Blood version is pinned separately in `tools/package.blood` and has
to be changed together with the one in `workspace.blood`.

## Tests

- Tests sit next to the code in `*_tests.blood` and are not part of the program.
- `blood test` in the root covers the workspace, `blood test` in `tools/` covers the tools. `check` runs
  both.
- `blood test` reports success even if a function that no test reaches does not compile. Only
  `blood check` finds that, so always run both.
