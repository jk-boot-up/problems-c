# 1463. Cherry Pickup II — v2: Row by row for both robots

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/cherry-pickup-ii/)

## Problem

Two robots start in the upper left and upper right corner and go down one row per step, each to one of the three cells below. Each cell is collected once, also if both stand on it. Return the largest number of cherries.

**Example**
```
[[3,1,1],[2,5,1],[1,5,5],[2,1,1]] → 24
```

**Constraints**
* up to `70 × 70` cells with up to `100` cherries

## Approach: Row by row for both robots

> Both robots are always in the same row, so the state is just their two columns.

**Move together.** `best[a][b]` is the largest number of cherries if the robots are in the columns `a` and `b` of the current row. It comes from the nine combinations of columns in the row above. If `a == b`, the cell counts once. Two tables are enough. The robots never need to cross, so only `a <= b` is computed.

* Time: **O(rows · cols²)** — nine predecessors per state.
* Space: **O(cols²)** — two tables.

## Project layout

| Path | Contents |
|------|----------|
| `src/cherry_pickup_two.h` | Interface, with who frees what |
| `src/cherry_pickup_two.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_cherry_pickup_two.c` | Tests |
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

* [v1-recursion-with-memory](../v1-recursion-with-memory/README.md): Recursion with memory (`O(rows · cols²)` time, `O(rows · cols²)` space)
