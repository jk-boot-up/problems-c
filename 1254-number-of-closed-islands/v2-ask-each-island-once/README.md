# 1254. Number of Closed Islands — v2: Ask each island once

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-closed-islands/)

## Problem

In this grid **`0` is land** and `1` is water. An island is a 4-connected group of `0`s; it is **closed** if it is completely surrounded
by water (it does not touch the grid border). Return the number of closed islands.

**Example**
```
1 1 1 1 1 1 1 0
1 0 0 0 0 1 1 0
1 0 1 0 1 1 1 0      → 2
1 0 0 0 0 1 0 1
1 1 1 1 1 1 1 0
```

**Constraints**
* `1 <= rows, cols <= 100`

## Approach: Ask each island once

> The search of an island also reports whether it reached the border.

**One pass.** The search returns false if it leaves the grid. All four directions must be searched in any case, so that the whole island is marked; therefore, use `&` instead of `&&`.

* Time: **O(m · n)** — each cell is marked once.
* Space: **O(m · n)** — recursion depth in the worst case; the grid is used for the marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/number_of_closed_islands.h` | Interface, with who frees what |
| `src/number_of_closed_islands.c` | Solution |
| `tests/test_number_of_closed_islands.c` | Tests |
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

* [v1-sink-border-islands-then-count](../v1-sink-border-islands-then-count/README.md): Sink border islands, then count (`O(mn)` time, `O(mn)` space)
