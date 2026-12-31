# 885. Spiral Matrix III — v2: Walk the full spiral

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Simulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/spiral-matrix-iii/)

## Problem

Start at `(rStart, cStart)` in a grid, facing east, and walk in a clockwise spiral, also outside the grid. Return all cells of the grid in the order in which they are visited.

**Example**
```
rows = 1, cols = 4, start (0,0) → [[0,0],[0,1],[0,2],[0,3]]
```

**Constraints**
* `1 <= rows, cols <= 100`

## Approach: Walk the full spiral

> Sides of the lengths 1, 1, 2, 2, 3, 3, …; cells outside the grid are walked but not recorded.

**Turn after each side.** After every second side, the length grows by 1. Clockwise, the direction `(dr, dc)` becomes `(dc, -dr)`. Stop when all cells are recorded; at that time the spiral is at most about twice as wide as the longer side of the grid.

* Time: **O(max(rows, cols)²)** — cells of the spiral.
* Space: **O(1)** — besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/spiral_walk.h` | Interface, with who frees what |
| `src/spiral_walk.c` | Solution |
| `tests/test_spiral_walk.c` | Tests |
| `tests/test.h`, `tests/mem_check.h` | Tiny test framework and leak check |
| `animation/index.html` | Animated walkthrough with spoken narration |
| `HOW_TO_RUN.md`, `.html`, `.pdf` | How to run this project, step by step |

## Build and test

Step-by-step guide: [Markdown](HOW_TO_RUN.md), [HTML](HOW_TO_RUN.html) or [PDF](HOW_TO_RUN.pdf).

This folder is a standalone project. It needs only `make` and a C11 compiler (GCC or Clang).

```bash
make test
```

The tests run with the address and undefined-behaviour sanitizers, and fail if the code leaks memory.

## Animation

Open [`animation/index.html`](animation/index.html) in a browser. It has three tabs:

* **Problem:** the statement and the key idea.
* **Walkthrough:** pick a scenario and press **Play**. Each step is animated and read aloud by your browser's speech
  engine (use the 🔊 *Narration* button to turn the voice on or off; Amy reads unless you choose another voice from the list). Keys: space = play/pause, ← / → = step, 1–9 = scenario.
* **Complexity:** time and space cost, plotted against the common growth curves, and compared with the other approaches.

Switch between Light, Medium and Dark themes in the header.

## Other approaches

* [v1-number-the-cells-by-a-formula](../v1-number-the-cells-by-a-formula/README.md): Number the cells by a formula (`O(rows · cols · log(rows · cols))` time, `O(rows · cols)` space)
