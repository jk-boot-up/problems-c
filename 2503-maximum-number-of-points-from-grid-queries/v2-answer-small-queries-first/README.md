# 2503. Maximum Number of Points From Grid Queries — v2: Answer small queries first

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-number-of-points-from-grid-queries/)

## Problem

For each query `q`, begin in the upper left cell. A cell can be entered only if its value is less than `q`; each new cell gives one point. Moves go in four directions. Return the largest number of points for each query.

**Example**
```
[[1,2,3],[2,5,7],[3,5,1]], [5,6,2] → [5,8,1]
[[5,2,1],[1,1,2]], [3]             → [0]
```

**Constraints**
* up to `10^5` cells and `10^4` queries

## Approach: Answer small queries first

> A larger query reaches everything that a smaller one does, so the search can simply go on.

**Offline with a heap.** Sort the queries. The heap holds the border of the visited area, smallest value first. For each query, take cells from the heap as long as their value is less than `q` and add their neighbours. The count continues with the next query.

* Time: **O(N log N + k log k)** — `N` cells, `k` queries.
* Space: **O(N + k)** — heap, marks and the order of the queries.

## Project layout

| Path | Contents |
|------|----------|
| `src/grid_queries.h` | Interface, with who frees what |
| `src/grid_queries.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_grid_queries.c` | Tests |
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

* [v1-one-search-per-query](../v1-one-search-per-query/README.md): One search per query (`O(k · N)` time, `O(N)` space)
