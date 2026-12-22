# Animaniacs: Lights, Camera, Action! (GBA) decompilation

Made with [decompdecomp](https://github.com/n-delic/decompdecomp) and AI agents. Each file in `src/` is one function whose C compiles to the game's own bytes with `agbcc -mthumb-interwork -O2`. This is the matched C only, not yet a tree that rebuilds the game, and no game files are included. Some address ranges need other settings: see `compiler_ranges.txt`.

## Progress (22 December 2026)

| | Functions | Bytes of code |
|---|---|---|
| Matched | 510 of 510 (100.0%) | 99,834 of 99,834 (100.00%) |
| Still open | 0 | 0 |

![Decompilation progress map](progress/decompdecomp-progress.svg)

Green: matched. Gold: attempted. Grey: open. Red: set aside.
