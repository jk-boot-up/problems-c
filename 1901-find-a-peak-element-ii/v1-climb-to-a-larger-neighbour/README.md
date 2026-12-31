# 1901. Find a Peak Element II — v1: Climb to a larger neighbour

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-a-peak-element-ii/)

## Problem

No two neighbouring cells are equal; outside the grid the value is -1. Return the position `[i, j]` of any element that is larger than its neighbours in all four directions.

**Example**
```
[[1,4],[3,2]]                      → [0,1] (or [1,0])
[[10,20,15],[21,30,14],[7,16,32]]  → [1,1] (or [2,2])
```

**Constraints**
* `1 <= m, n <= 500`

## Approach: Climb to a larger neighbour

> Start anywhere and always move to a larger neighbour.

**Hill climbing.** The values rise with each step, so no cell is visited twice and the walk ends at a peak. In a winding grid it can pass almost half of all cells.

* Time: **O(m · n)** — in the worst case.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/peak_in_grid.h` | Interface, with who frees what |
| `src/peak_in_grid.c` | Solution |
| `tests/test_peak_in_grid.c` | Tests |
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

* [v2-binary-search-over-the-columns](../v2-binary-search-over-the-columns/README.md): Binary search over the columns (`O(m log n)` time, `O(1)` space)
