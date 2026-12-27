# ADR 0001: Blood as the language, pinned to one version

- **Status:** Accepted 2026-12-27 (the language itself was set by the owner)
- **Date:** 2026-12-27
- **Deciders:** project owner

## Context

LARP is written in Blood. The installed version is 0.0.25. Its own documentation calls it early
pre-alpha with no backward compatibility before 1.0, and releases came almost daily in the week before
this decision. By our dependency rules (brief, section 3) that would normally rule it out.

Measured on the owner's PC (i5-13600K, CachyOS, KDE on Wayland) with throwaway test programs:

| Check | Result |
|---|---|
| Start of a minimal program | about 2 ms, 106 KB binary, needs only the C library |
| Build of a minimal program | about 0.4 s |
| Wayland window from Blood | works, including events delivered to a Blood function |
| Shell on a pseudo-terminal from Blood | works without any C code |

## Decision

1. Blood is the only implementation language. We accept its immaturity as a deliberate exception.
2. The version is pinned with `toolchain: "0.0.25"` in `workspace.blood`. An upgrade is a change of its
   own: read the upgrade notes, run all tests, compare all benchmarks.
3. No Blood packages, only the standard library. Fewer moving parts, and full control.
4. C is allowed in `platform/vendor/` only, for two things Blood cannot do itself:
   - the tables `wayland-scanner` generates from the protocol files, and lookups of their addresses;
   - functions that return the address of a Blood callback. Passing a `@c_fn` function to C directly
     was refused in every form tried with 0.0.25.

## Consequences

- An upgrade can cost real work. Pinning lets us choose when.
- Compiler bugs are possible. We keep a small reproduction for each one and work around it in one
  place, with a comment that says why.
- There is no formatter yet, so style depends on review and `blood lint`.
- Small, simple code with few language tricks is the best protection against changes in the language.

## Reconsider if

- a compiler bug blocks a story and has no reasonable workaround;
- an upgrade repeatedly costs more than the features between upgrades;
- Blood is no longer maintained.
