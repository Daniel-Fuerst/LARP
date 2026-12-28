# ADR 0006: LARP is published under the MIT licence

- **Status:** Accepted 2026-12-28
- **Date:** 2026-12-28
- **Deciders:** project owner

## Context

The repository is going to be public. Without a licence nobody may use, change or share the code. A licence is hard
to change later, because everyone who contributed has to agree.

## Decision

MIT, in `LICENSE`. It is short, well known and lets everyone use LARP. Blood and the Wayland protocols
that have a licence notice in `platform/vendor/` use the same terms.

## Consequences

- Others may sell LARP or build closed programs from it, as long as they keep the notice.
- Code under GPL cannot be copied into LARP. Other terminals such as kitty can be looked at for behaviour, not
  for code.
- Contributions come under the same licence.

## Reconsider if

- a dependency or a patent question needs other terms.
