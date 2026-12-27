# Benchmarks

## Writing one

A benchmark is a public function `bench_sNNN_...` next to the code it measures. It takes a
`std.perf.Bencher` and needs no system access (`blood guide perf`). `blood bench` runs all of them.

`bench_s000_reference` does fixed work and must never change. If it differs between two versions, the
machine was disturbed and the other results of that run deserve doubt too.

## Comparing with `main`

```sh
cd tools && blood run larp.tools.main -- bench
```

This compares the working tree, including changes that are not committed, with `main`. Another baseline
can be named, such as `-- bench HEAD`. The baseline is checked out in `.bench/baseline`, which Git ignores.

Both versions run ten times in turns, and the side that goes first alternates. The median of each run is
one sample. The exit code is 1 if any benchmark is slower.

| Result | Meaning | Passes |
|---|---|---|
| same | no difference above the tolerance | yes |
| faster | certainly faster by more than the tolerance | yes |
| SLOWER | certainly slower by more than the tolerance | no |
| UNCLEAR | slower by more than the tolerance, but the runs vary too much to be sure | no |
| new, removed | exists on one side only, so there is nothing to compare | yes |

"Certainly" is the 95 % confidence range of `std.perf.stats`. An unclear result fails because passing it
would hide a regression; run it again on a quieter machine. A `main` without any code has no baseline;
the script says so and passes.

## Tolerance: 5 %

Measured on 2026-12-27 on the owner's PC (i5-13600K, Blood 0.0.25), with other programs running (load
average about 10 on 20 threads):

| Comparison | Result |
|---|---|
| Identical code, five comparisons | -0.5 % to +0.3 % |
| Reference benchmark with 8 % more work | +8.3 %, refused |

5 % is ten times the noise seen and still finds the planted slowdown. The reference benchmark hardly uses
memory. Benchmarks that do may vary more, so check the noise again when S001 adds the first real ones.
The value is `TOLERANCE_PERMILLE` in `tools/main.blood`.

Benchmarks never run at the same time as each other or as the tests, because that would falsify them.
