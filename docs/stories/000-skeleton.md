# S000: Project skeleton, tests and benchmarks

- **Status:** In review · **Order:** 1 · **Depends on:** –

## Story

As the owner, I want a project where building, testing and measuring work from the first day, so that
every later story is checked the same way.

## Acceptance scenarios

**Scenario: build and test**
- Given a fresh checkout on Linux with Blood 0.0.25 and the system libraries
- When I follow `README.md`
- Then the program builds, all tests pass and `blood lint` has no findings

**Scenario: the layers are enforced**
- Given a function in `core` or `render` that asks for system access, declares C functions or uses
  `std.Unsafe`
- When the tests run
- Then a lint test fails and names the file and line

**Scenario: benchmarks compare two versions**
- Given a change and the version on `main`
- When I run the benchmark script
- Then both are measured alternately on the same machine
- And it reports the difference and fails on a regression above the documented tolerance

## Tests

- The lint test has its own tests with allowed and refused examples.
- The comparison logic is tested with fixed numbers.

## Notes

- Creates the workspace of ADR 0002, `README.md`, `docs/architecture.md` and the git repository.
- Hosting is left open (owner, 2026-12-27): no remote and no CI for now. The checks run locally through
  one script, `check` in `tools/`.
- The benchmark tolerance is 5 %. How it was measured is in `docs/benchmarks.md`.
