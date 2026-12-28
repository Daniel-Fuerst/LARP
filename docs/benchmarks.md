# Benchmarks

## Writing one

A benchmark is a public function `bench_sNNN_...` next to the code it measures. It takes a
`std.perf.Bencher` and needs no system access (`blood guide perf`). `blood bench` runs all of them.

All benchmarks are compiled into one program. A new one can slow the others down without any change to LARP,
because the compiler arranges a function differently once it has more callers. S005 saw up to 20 %. So call
the hot functions through one shared helper marked `@inline(never)`, such as `print_to` in
`render/painter_bench.blood`.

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

## When times and work disagree

`blood --json bench --hw` also counts instructions, cycles and mispredicted branches. Where data happens to
lie in memory changes times, too: one unused buffer of 3,000 bytes in the painter moved them by up to 2.5 %
(found in S013). So if a time gets worse, compare the cycles of both versions before looking for a cause
in the code. They hardly depend on other programs. The comparison with `main` still decides.

## Fixed boundaries for inlining

Blood decides from the size of the whole program what it inlines. So a new function anywhere, even a new
benchmark, could make the terminal 20 % slower without touching it (found in S007). In the hot paths of
`core` and `render` nothing is left to that decision:

- `feed`, `print_text`, `print_character` and the handlers for sequences are `@inline(never)`: each is
  compiled once and for itself.
- The small functions they use for every character or parameter are `@inline(always)`.
- The same goes for drawing: `find_missing`, `draw`, `paint_cell` and `fill_blend` stay apart, what they use for
  every cell or mixture goes into them.

A new function on this path needs one of the two. `blood bench --hw` shows the number of instructions, which
hardly varies between runs: if it changes in a benchmark that a change has nothing to do with, a boundary is
missing. Always measure all benchmarks together, because `-k` builds a smaller program.

## Size changes and history (S006, S007)

| Benchmark | Measured on 2026-12-27 |
|---|---|
| `bench_s006_reflow_full_history`: 10,000 rows from 100 to 60 columns and back | 2.7 ms for both |
| `bench_s007_text_with_history`: like `bench_s001_plain_text` with 10,000 rows of history | 1,075 MB/s |
| `bench_s007_look_through_history`: one step of the wheel, in a window of 1920x1080 | 0.69 ms |

## Settings and themes (S008)

`bench_s016_settings_and_theme` reads settings and a theme that sets every value: 0.008 ms. It replaces
`bench_s008_settings_and_theme`, whose theme was always refused at line 21, so that it measured much less
than it said. A test now makes sure that its theme is read. The limit is
1 ms. Finding and opening the files comes on top and is part of the time to the first frame.

## Drawing (S003)

A window of 1920x1080 with cells of 9x20 pixels, full of coloured text. Measured on 2026-12-27.

| Benchmark | Measured | Budget |
|---|---|---|
| `bench_s003_one_row` | 0.02 ms | 2 ms for a key press |
| `bench_s003_full_screen` | 1.1 ms | 6 ms |
| `bench_s003_scroll_one_line` | 1.2 ms | 6 ms |

ADR 0003 expected full repaints to be close to the budget and planned to move existing pixels when
scrolling. With a fifth of the budget used, scrolling simply repaints. Copying a finished frame to the
compositor comes on top; the budgets below include it.

## The budgets of the brief (S005)

`blood bench` allows no system access. What needs real programs and a real window is in the package
`measure`, which is not part of LARP. It uses a KWin without a display, so nothing appears on the desktop.
`check` and `bench` run it last. Alone, after building LARP:

```sh
blood run --release larp.measure.main -- report ./larp
```

Without `--release` the measuring program itself is slow, and that would count as LARP's time.

It fails if a limit is exceeded. A value above the goal is only pointed out. Measured on 2026-12-27 on the
owner's PC with other programs running:

| Measurement | Measured | Goal | Limit |
|---|---|---|---|
| Start to first frame, median of 30 | 5.6 ms | 15 ms | 30 ms |
| Start to first frame, slowest of 30 | 7.3 ms | 15 ms | 30 ms |
| First start ever, without the font cache | 11.1 ms | – | – |
| Start on the slower efficiency cores | 7.6 ms | 15 ms | 30 ms |
| Key to frame, LARP's own processor time, 99 of 100 | 0.09 ms | – | 2 ms |
| Key to frame with all waits, median | 0.14 ms | – | – |
| Frame in which all 10,550 cells are new, 99 of 100 | 4.5 ms | – | 6 ms |
| New terminal with a running program (S002) | 0.55 ms | – | – |
| Wake-ups of an idle window in 10 seconds | 0 | – | 0 |
| Private memory of a new window, the most of three (2026-12-28) | 8.9 MB | – | 15 MB |

| Terminal | Start to first frame | Private memory |
|---|---|---|
| LARP | 5.2 ms | 6 MB |
| kitty | 93 ms | 72 MB |
| Konsole | 74 ms | 26 MB |

**The clock of the processor decides more than the code.** With the power profile "balanced", a PC that has
nothing to do lowers its clock to 800 MHz. The same program then took 15 to 18 ms to start, and a completely
new frame took 9 ms instead of 2. That is above the goal for the start and above the 6 ms for a frame. So
two cores are kept busy while the budgets are checked; otherwise the result would depend on what else the
PC does. The lines "idle PC" show the times without that, for information. They vary a lot from run to run.

What the numbers mean:

- **Private memory** is what only LARP uses, half a second after the first frame, for a window of 100x30 with an
  empty history. A larger window or display scale needs more. The report also shows the memory after much output;
  that has no limit, because the user chooses how many rows are kept.
- **First frame** is when a program hands its first picture to the compositor. The Wayland library reports
  that for every program, so all three are measured the same way. The compositor then needs up to one
  period of the display to show it, which no terminal can influence.
- **Own processor time** leaves out what the shell and the compositor do. The line with all waits includes
  handing over the key and the echo, but not the display.
- **Efficiency cores** stand in for a slower computer. Limiting the frequency needs root.
- **Allocations** are checked by a test, not here: `S005 typing and scrolling need no memory once the window
  is warm`. It covers LARP's own code. The Wayland library allocates a little for each request.

**Comparison with `main`:** the start time is also compared between both versions. Each of the 12 samples is
the best of six starts, because a busy machine can only make a start slower. Identical programs differed by
-5.8 % to +8.6 % in eight comparisons, so the tolerance is 15 %. Slow growth over many changes is caught by
the goal and the limit.

**What was tried:** `bench_s005_many_colours` draws text that changes its colour every seven characters.
Keeping the mixtures of 64 pairs of colours made it 9 % faster. Mixing eight pixels at a time with vector
operations was no faster than looking the mixtures up: a frame of 8 MB is limited by the memory.
