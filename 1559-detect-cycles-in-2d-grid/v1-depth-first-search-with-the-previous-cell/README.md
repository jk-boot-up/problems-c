# 1559. Detect Cycles in 2D Grid — v1: Depth-first search with the previous cell

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Union Find &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/detect-cycles-in-2d-grid/)

## Problem

Return whether the grid contains a cycle of cells with the same letter: at least 4 cells, moving in four directions, without going straight back to the previous cell.

**Example**
```
[[a,a,a,a],[a,b,b,a],[a,b,b,a],[a,a,a,a]] → true
[[a,b,b],[b,z,b],[b,b,a]]                 → false
```

**Constraints**
* `1 <= m, n <= 500`

## Approach: Depth-first search with the previous cell

> A visited cell that is not the one we came from proves a cycle.

**Search each region.** From each unvisited cell, visit all equal neighbours. Skip only the cell from which we came; any other visited neighbour is reached in a second way. An explicit stack avoids deep recursion.

* Time: **O(m · n)** — each cell once.
* Space: **O(m · n)** — marks and stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/cycles_in_grid.h` | Interface, with who frees what |
| `src/cycles_in_grid.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_cycles_in_grid.c` | Tests |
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

* [v2-union-with-right-and-lower-neighbour](../v2-union-with-right-and-lower-neighbour/README.md): Union with right and lower neighbour (`O(m · n)` time, `O(m · n)` space)
