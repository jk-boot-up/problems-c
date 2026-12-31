# 766. Toeplitz Matrix — v2: Compare with the upper left neighbour

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/toeplitz-matrix/)

## Problem

A matrix is Toeplitz if all diagonals from the upper left to the lower right contain equal values. Return whether this is the case.

**Example**
```
[[1,2,3,4],[5,1,2,3],[9,5,1,2]] → true
[[1,2],[2,2]]                   → false
```

**Constraints**
* up to `20 × 20` values

## Approach: Compare with the upper left neighbour

> If every cell equals its upper left neighbour, each diagonal has one value.

**Local test.** Equality passes along a diagonal from cell to cell, so comparing neighbours is enough. Row by row, only the previous row is needed, which also helps if the matrix does not fit into memory.

* Time: **O(m · n)** — one comparison per cell.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/toeplitz_matrix.h` | Interface, with who frees what |
| `src/toeplitz_matrix.c` | Solution |
| `tests/test_toeplitz_matrix.c` | Tests |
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

* [v1-one-value-per-diagonal](../v1-one-value-per-diagonal/README.md): One value per diagonal (`O(m · n)` time, `O(m + n)` space)
