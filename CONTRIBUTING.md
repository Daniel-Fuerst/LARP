# Contributing to LARP

Thank you for helping. Bug reports, themes, documentation and code are all welcome.

## Reporting a bug

Open an issue with the bug form. The most useful reports name the program, the compositor and the shortest way to see
the problem. Report vulnerabilities [privately](SECURITY.md) instead.

## Changing code

1. **Ask first** for anything larger than a small fix. Work follows [stories](docs/stories/README.md) that the
   owner confirms, and the [brief](docs/brief.md) rules some things out, such as new dependencies without a decision.
2. Read the [architecture](docs/architecture.md). `core` and `render` have no system access, and a test refuses it.
3. Write the test first. Its name starts with the ID of the story: `test "S001 ..."`.
4. Keep hot paths free of allocations, and drawing code free of fixed colours and sizes. A new visible element gets its
   own values in [theming.md](docs/theming.md).
5. Update the documents in the same change: [sequences](docs/sequences.md), [settings](docs/settings.md),
   [keys](docs/keys.md).

Blood is pinned to 0.0.25 and has no formatter in that version: four spaces, lines up to 100 characters, no trailing `;`,
`pub` or `priv` on every item. Comments give the reason. Everything is written in English.

## Before you open a pull request

```sh
blood check && blood lint
blood test
cd tools && blood run larp.tools.main -- check
```

The last command also compares all benchmarks with `main`, so run it on a quiet machine. It exits with 0 only if everything
passed. The tests of the window need `kwin_wayland` and `kscreen-doctor`. If you cannot run something, say so in
the pull request.

One topic for each pull request, please. Contributions are published under the [MIT licence](LICENSE).

[CLAUDE.md](CLAUDE.md) holds the same rules for coding agents.
