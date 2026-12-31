# 1424. Diagonal Traverse II — v1: Buckets by i + j

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/diagonal-traverse-ii/)

## Problem

Given a jagged 2-D list `nums` (rows may have different lengths), return all elements in diagonal order: anti-diagonals `i + j = 0, 1, 2,
…`, each read from bottom-left to top-right.

**Example**
```
[[1,2,3],[4,5,6],[7,8,9]] → [1,4,2,7,5,3,8,6,9]
[[1,2,3,4,5],[6,7],[8],[9,10,11],[12,13,14,15,16]] → [1,6,2,8,7,3,9,4,12,10,5,13,11,14,15,16]
```

**Constraints**
* Up to `10^5` elements in total

## Approach: Buckets by i + j

> Cells on one anti-diagonal share i + j; bucket them, visiting rows bottom-up so each bucket is already in output order.

**Group by diagonal.** Element `(i, j)` belongs to diagonal `i + j`. Walk the rows from the **last** to the first and append each element to
its diagonal's bucket: within a bucket the larger `i` comes first, which is the bottom-left-to-top-right order. Concatenate the buckets.
Only existing cells are touched, which matters for very jagged input.

* Time: **O(N)** — `N` elements.
* Space: **O(N)** — the buckets.

## Project layout

| Path | Contents |
|------|----------|
| `src/diagonal_traverse_ii.h` | Interface, with who frees what |
| `src/diagonal_traverse_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_diagonal_traverse_ii.c` | Tests |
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

* [v2-breadth-first-search](../v2-breadth-first-search/README.md): Breadth-first search (`O(N)` time, `O(d)` space)
