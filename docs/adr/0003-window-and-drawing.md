# ADR 0003: Own Wayland window, drawn by the CPU

- **Status:** Accepted 2026-12-27 (Wayland only: decided by the owner, 2026-12-27)
- **Date:** 2026-12-27
- **Deciders:** project owner

## Context

Startup time and typing speed matter most. Measured on the owner's PC, two 1920x1080 displays at 165 Hz:

| Step | Time |
|---|---|
| Connect to Wayland | 0.1–0.3 ms |
| Set up OpenGL | 16–37 ms |
| Set up Vulkan | 9–17 ms |
| Look up the default font (fontconfig) | 5–12 ms |
| Load a font and draw the ASCII characters (FreeType) | 1–3 ms |
| Plain 960x600 window from Blood | sent after 1–2 ms, displayed after 4–9 ms |
| Draw one row of text, 213 columns, simple Blood code | 0.05–0.2 ms |
| Draw a full 1920x1080 screen of text, same code | 2.7–5.5 ms, first pass 15 ms |

The drawing figures come from a small untuned test with made-up glyphs, not from finished code.

## Options

1. **Wayland directly, CPU drawing into shared memory.** Fastest start, few parts, all of it ours. Full
   repaints cost CPU time.
2. **Wayland directly, GPU drawing.** Fast repaints at any size, but setup alone uses up or exceeds
   the 15 ms goal.
3. **Blood's `ui` package.** Least work, but needs wgpu and Vulkan, reserves about 128 MiB of GPU
   memory by default, and would give up control. Ruled out by the brief.
4. **SDL or GTK.** More dependencies and startup work for little that we need.

## Decision

Option 1.

- `platform` uses `wayland-client`, `xkbcommon`, FreeType and fontconfig, each behind an interface of
  our own.
- Two shared memory buffers. Only rows that changed since that buffer was last used are repainted. New
  frames follow the compositor's frame signal, but the first change after a pause is drawn at once.
- Glyphs are drawn once into a cache and then reused.
- The font file found by fontconfig is remembered on disk. The entry is checked against the file and the
  settings, and looked up again in the background if anything changed.
- One thread and one event loop (`epoll`) for window, shell output, child exit, timers and file changes.
  Output is read in limited portions per turn, so input is never starved.
- The shell starts before the window is finished, with the size from the settings, and is resized if
  the compositor chooses another size.
- Pointer shapes use the `cursor-shape` protocol, so no cursor images are loaded.
- The title bar comes from the compositor where it offers one, as KDE does.

## Consequences

- Full repaints at 165 Hz have to fit in 6 ms. The simple code is close to that, so scrolling moves
  existing pixels and the drawing loop gets tuned against benchmarks.
- 4K displays have four times the pixels. That is the main risk of this decision.
- Compositors without their own title bars, such as GNOME, show LARP without one until a later story.

## Reconsider if

- full repaints miss the display rate after tuning. First try SIMD, then drawing in several threads, then
  a GPU path that takes over after the first frame, behind the same interface;
- features such as images need the GPU.
