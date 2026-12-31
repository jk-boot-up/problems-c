# 1219. Path with Maximum Gold — v1: Backtracking from every cell

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/path-with-maximum-gold/)

## Problem

Each grid cell holds some gold (0 means empty). You may start and stop at any cell with gold, move up/down/left/right, never visit a
cell twice and never enter an empty cell. Return the most gold you can collect.

**Example**
```
[[0,6,0],[5,8,7],[0,9,0]] → 24   (9 → 8 → 7)
[[1,0,7],[2,0,6],[3,4,5],[0,3,0],[9,0,20]] → 28
```

**Constraints**
* `1 <= m, n <= 15`, at most 25 cells contain gold

## Approach: Backtracking from every cell

> Start a backtracking walk from every gold cell, temporarily emptying cells on the current path.

**DFS with undo.** From a cell, take its gold, set it to 0 so the path cannot reuse it, try the four neighbours, then restore it. Run this
from every gold cell and keep the best total.

* Time: **O(k · 3ᵏ)** — `k <= 25` gold cells; after the first move each step has at most 3 new directions.
* Space: **O(k)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/path_with_maximum_gold.h` | Interface, with who frees what |
| `src/path_with_maximum_gold.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_path_with_maximum_gold.c` | Tests |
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

* [v2-remember-sets-of-visited-cells](../v2-remember-sets-of-visited-cells/README.md): Remember sets of visited cells (`O(k · 2ᵏ)` time, `O(k · 2ᵏ)` space)
