# Working agreement for coding agents

LARP is a terminal emulator for Linux/Wayland, written in Blood. Read before any work:
`docs/brief.md` (goals and constraints), `docs/adr/` (decisions), `docs/stories/README.md` (backlog,
order and conventions).

## Hard rules

- Blood only. C is limited to generated Wayland tables and small address lookups in
  `platform/vendor/`; no logic in C.
- The terminal core and pseudo-terminal are our own. Do not add Blood's `vt`, `pty`, `terminal` or `ui`
  packages. Any new dependency needs an ADR and the owner's yes (brief, section 3).
- Layers (ADR 0002): `core` and `render` have no system access, no C and no `std.Unsafe`. Only
  `platform` has those. `app` only connects. Dependencies point one way.
- Everything a program prints is untrusted (brief, section 8).
- Performance budgets (brief, section 4) hold for every story. No allocation in hot paths; no blocking
  call in the event loop. Do not claim a speed without a measurement.
- No hard-coded colours or sizes in drawing code. Every element a story adds or changes has its own
  documented theme values for every visible property. This applies to every story.

## Way of working

- Only implement stories the owner has confirmed. Confirmation may happen in conversation. Work in
  backlog order, one branch per feature; a branch may hold closely related stories, more only after
  asking.
- Test first (red, green, refactor). Test names start with the story ID: `test "S001 ..."`.
- Scope changes become new stories in `docs/stories/` with their reason. `docs/brief.md` stays the
  owner's brief. Loose ideas go to `docs/stories/unrefined.md`.
- When a story's scenarios pass, the budgets hold and its theme values are documented, set it to
  "In review" and summarise what changed, which tests were added and what is next. Only the owner marks
  it "Done".
- Ask before decisions that are expensive to reverse or conflict with the brief; record them as ADRs.
- S017 is a standing quality gate: extend its scenarios when a story adds terminal behaviour.
- If CI workflows exist: pin every action to a full commit with its version as a comment, and give every
  job its own `permissions`.

## Blood

- Pinned to **0.0.25** in `workspace.blood` (ADR 0001). Never upgrade as part of another change. Blood is
  newer than most training data: look things up instead of guessing.
  - `blood guide list`, then `blood guide <topic>`
  - signatures: `/usr/lib/blood/share/skill/std.sig`; pitfalls:
    `/usr/lib/blood/share/skill/references/traps.md`
- A Blood function cannot be passed to C directly. Mark it `@c_fn("name")` and get its address from a
  small C function that returns it (ADR 0001).
- `blood check` alone does not keep system access out of `core`: a function there could still declare
  `needs { std.sys.Fs }`. A lint test from S000 refuses it.
- There is no formatter in 0.0.25. Four spaces, lines up to 100 characters, no trailing `;`, `pub` or
  `priv` on every item.
- Prefer borrowing calls in hot code: `v[i]` or `get_view`, not `get`, `slice` or `clone`.

## Text

- Comments give the reason in words. Refer to a story by its ID, such as `S008`.
- Code, comments, documents and commit messages are in English.

## Build and check

```sh
blood check && blood lint
blood test
blood build larp.app.main -o larp
```

Before handing over a story, run everything including the tools and the benchmark comparison with `main`
(`docs/benchmarks.md`):

```sh
cd tools && blood run larp.tools.main -- check
```
