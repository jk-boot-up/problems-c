# 1329. Sort the Matrix Diagonally — v1: Collect all diagonals

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sort-the-matrix-diagonally/)

## Problem

Sort each diagonal of the matrix, from the upper left to the lower right, in ascending order. Return the matrix.

**Example**
```
[[3,3,1,1],[2,2,1,2],[1,1,1,2]] → [[1,1,1,1],[1,2,2,2],[1,2,3,3]]
```

**Constraints**
* up to `100 × 100` values from `1` to `100`

## Approach: Collect all diagonals

> Put the values into one heap per diagonal and take them out in order.

**Heaps by difference.** `row - column` is the same for all cells of a diagonal and serves as the number of its heap. The second pass takes the smallest value from the heap for each cell. This does not depend on the range of the values.

* Time: **O(m · n · log min(m, n))** — one insertion and one removal per cell.
* Space: **O(m · n)** — the heaps.

## Project layout

| Path | Contents |
|------|----------|
| `src/diagonal_sort.h` | Interface, with who frees what |
| `src/diagonal_sort.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `tests/test_diagonal_sort.c` | Tests |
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

* [v2-counting-sort-per-diagonal](../v2-counting-sort-per-diagonal/README.md): Counting sort per diagonal (`O(m · n)` time, `O(1)` space)
