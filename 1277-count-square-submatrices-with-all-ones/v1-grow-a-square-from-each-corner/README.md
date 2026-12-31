# 1277. Count Square Submatrices with All Ones — v1: Grow a square from each corner

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-square-submatrices-with-all-ones/)

## Problem

Return how many square submatrices of a binary matrix contain only ones.

**Example**
```
[[0,1,1,1],[1,1,1,1],[0,1,1,1]] → 15
[[1,0,1],[1,1,0],[1,1,0]]       → 7
```

**Constraints**
* `1 <= m, n <= 300`

## Approach: Grow a square from each corner

> For every top-left corner, enlarge the square while the new border is all ones.

**Check only the new border.** A square of side `k + 1` is valid if the one of side `k` was and the added row and column hold only ones.

* Time: **O(m · n · min(m, n)²)** — each border cell of each growing square.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/count_square_submatrices.h` | Interface, with who frees what |
| `src/count_square_submatrices.c` | Solution |
| `tests/test_count_square_submatrices.c` | Tests |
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

* [v2-dp-on-the-bottom-right-corner](../v2-dp-on-the-bottom-right-corner/README.md): DP on the bottom-right corner (`O(m · n)` time, `O(n)` space)
