# 1925. Count Square Sum Triples — v1: Two pointers for each c

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-square-sum-triples/)

## Problem

Return the number of triples `(a, b, c)` with `1 <= a, b, c <= n` and `a² + b² = c²`. `(3, 4, 5)` and `(4, 3, 5)` are different.

**Example**
```
n = 5  → 2
n = 10 → 4
```

**Constraints**
* `1 <= n <= 250`

## Approach: Two pointers for each c

> For every c, find the pairs with the right sum like in a sorted array.

**Integers only.** For fixed `c`, start with `a = 1` and `b = c - 1`. If the sum of squares is too small, raise `a`; if too large, lower `b`; if equal, count two triples and move both.

* Time: **O(n²)** — a linear scan per `c`.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/count_square_triples.h` | Interface, with who frees what |
| `src/count_square_triples.c` | Solution |
| `tests/test_count_square_triples.c` | Tests |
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

* [v2-compute-c-from-a-and-b](../v2-compute-c-from-a-and-b/README.md): Compute c from a and b (`O(n²)` time, `O(1)` space)
