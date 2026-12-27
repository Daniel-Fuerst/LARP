# Unrefined points

Ideas and open points that are not stories yet. A refined entry becomes a story and leaves this file.

- Answers to status requests (`CSI c`, `CSI 5 n`, `CSI 6 n`). Programs such as vim, tmux and fish ask for
  them, and ADR 0002 plans reply bytes from `core`, but no story covers them. Found during S001. Best before
  or together with S004, because S017 checks these programs from then on.
- Application keypad mode (`ESC =`). Few programs use it, and most users expect digits. Found during S004.
- Own title bar for compositors that do not provide one, such as GNOME (ADR 0003).
- Converter for themes of other terminals (ADR 0005).
- Input methods for Japanese, Chinese and others (`text-input-v3`).
- Follow the desktop's light or dark mode; needs D-Bus or another way to learn it (ADR 0005).
- Desktop file, icon and an Arch package.
