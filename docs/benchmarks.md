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

5 % is ten times the noise of the reference benchmark and still finds the planted slowdown. The
benchmarks of S001 vary more: -1.6 % to +1.5 % in one comparison of identical code. The value is
`TOLERANCE_PERMILLE` in `tools/main.blood`.

Benchmarks never run at the same time as each other or as the tests, because that would falsify them.

## Throughput of the terminal (S001)

Output to an 80x24 screen in `core`, without drawing. Measured on 2026-12-27 on the same PC; nothing is
allocated. The targets are about three quarters of the first measurement. The comparison with `main`
catches single slowdowns, the target many small ones that add up. It is not checked automatically.

| Benchmark | Measured | Target |
|---|---|---|
| `bench_s001_plain_text` | 1,070 MB/s | 800 MB/s |
| `bench_s001_coloured_text` | 280 MB/s | 210 MB/s |
| `bench_s001_cursor_movement` | 258 MB/s | 190 MB/s |
| `bench_s001_unicode_text` | 188 MB/s | 140 MB/s |

`blood bench -k s001` shows the current values.

## Drawing (S003)

A window of 1920x1080 with cells of 9x20 pixels, full of coloured text. Measured on 2026-12-27.

| Benchmark | Measured | Budget |
|---|---|---|
| `bench_s003_one_row` | 0.02 ms | 2 ms for a key press |
| `bench_s003_full_screen` | 1.1 ms | 6 ms |
| `bench_s003_scroll_one_line` | 1.2 ms | 6 ms |

ADR 0003 expected full repaints to be close to the budget and planned to move existing pixels when
scrolling. With a fifth of the budget used, scrolling simply repaints. Copying a finished frame to the
compositor comes on top; S005 measures both together.

## Starting a program (S002)

`blood bench` allows no system access, so timings that need it are in the package `measure`, which is not
part of LARP: `blood run larp.measure.main`.

| Measurement | Measured on 2026-12-27 |
|---|---|
| `s002_start_program`: new terminal and running program, median of 200 | 0.32 to 0.58 ms in three runs |

The machine was busy (load average above 10), which explains the spread. S005 adds these timings to the
comparison.
