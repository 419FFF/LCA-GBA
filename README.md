# Animaniacs: Lights, Camera, Action! (GBA) decompilation

Made with [decompdecomp](https://github.com/n-delic/decompdecomp) and AI agents. Each file in `src/` is one function whose C compiles to the game's own bytes with `agbcc -mthumb-interwork -O2`. This is the matched C only, not yet a tree that rebuilds the game, and no game files are included.

## Progress (22 December 2026)

| | Functions | Bytes of code |
|---|---|---|
| Matched | 496 of 510 (97.3%) | 90,070 of 99,812 (90.24%) |
| Still open | 14 | 9,742 |

![Decompilation progress map](progress/decompdecomp-progress.svg)

Green: matched. Gold: attempted. Grey: open. Red: set aside.
