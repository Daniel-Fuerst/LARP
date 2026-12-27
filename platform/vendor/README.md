# C files

Only what Blood cannot do itself (ADR 0001):

- `addresses.c`: written by hand, returns addresses and does nothing else.
- All others are tables made by `wayland-scanner private-code` from the protocol files in
  `/usr/share/wayland-protocols`. Each file name is that of its protocol. Do not edit them.
- `tablet-v2.c` is only here because `cursor-shape-v1.c` refers to it.
- `xdg-activation-v1.c` lets a window ask for attention and a browser come to the front (S016).
- `fake-input.c` comes from `fake-input.xml` here. Only tests and measurements use it.
