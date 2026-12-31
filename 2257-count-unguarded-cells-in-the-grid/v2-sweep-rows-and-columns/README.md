# 2257. Count Unguarded Cells in the Grid — v2: Sweep rows and columns

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-unguarded-cells-in-the-grid/)

## Problem

In an `m × n` grid, guards see in all four directions until a wall or another guard blocks the view. Return how many empty cells no guard can see.

**Example**
```
m = 4, n = 6, guards = [[0,0],[1,1],[2,3]], walls = [[0,1],[2,2],[1,4]] → 7
m = 3, n = 3, guards = [[1,1]], walls = [[0,1],[1,0],[2,1],[1,2]]       → 4
```

**Constraints**
* `2 <= m * n <= 10^5`

## Approach: Sweep rows and columns

> Carry the information "a guard is looking" along each row and column in both directions.

**Four sweeps.** Go through a line and remember the last object: after a guard, the following empty cells are seen; a wall ends this. Doing this from left, right, top and bottom covers all views, and no cell is visited more than four times.

* Time: **O(m · n)** — four passes.
* Space: **O(m · n)** — the grid.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_unguarded.h` | Interface, with who frees what |
| `src/count_unguarded.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_count_unguarded.c` | Tests |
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

* [v1-rays-from-every-guard](../v1-rays-from-every-guard/README.md): Rays from every guard (`O(m · n)` time, `O(m · n)` space)
