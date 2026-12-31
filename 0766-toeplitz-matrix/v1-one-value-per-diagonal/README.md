# 766. Toeplitz Matrix — v1: One value per diagonal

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

## Approach: One value per diagonal

> Store the first value of each diagonal and compare all others with it.

**Diagonal number.** All cells of a diagonal have the same `row - column`. With `n - 1` added, this is an index into an array.

* Time: **O(m · n)** — each cell once.
* Space: **O(m + n)** — one entry per diagonal.

## Project layout

| Path | Contents |
|------|----------|
| `src/toeplitz_matrix.h` | Interface, with who frees what |
| `src/toeplitz_matrix.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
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

* [v2-compare-with-the-upper-left-neighbour](../v2-compare-with-the-upper-left-neighbour/README.md): Compare with the upper left neighbour (`O(m · n)` time, `O(1)` space)
