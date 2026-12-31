# 1351. Count Negative Numbers in a Sorted Matrix — v2: Staircase walk

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-negative-numbers-in-a-sorted-matrix/)

## Problem

A matrix is sorted in **non-increasing** order along every row and every column. Count its negative numbers.

**Example**
```
[[4,3,2,-1],[3,2,1,-1],[1,1,-1,-2],[-1,-1,-2,-3]] → 8
[[3,2],[1,0]] → 0
```

**Constraints**
* `1 <= m, n <= 100`

## Approach: Staircase walk

> Rows and columns are non-increasing, so the boundary of the negatives is a staircase you can walk in m + n steps.

**Staircase.** Start at the bottom-left. If the value is negative, everything to its right in that row is too: add `n - col` and move up.
Otherwise move right. Each step leaves a row or a column for good.

* Time: **O(m + n)** — each step leaves a row or a column.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_negatives.h` | Interface, with who frees what |
| `src/count_negatives.c` | Solution |
| `tests/test_count_negatives.c` | Tests |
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

* [v1-binary-search-in-each-row](../v1-binary-search-in-each-row/README.md): Binary search in each row (`O(m · log n)` time, `O(1)` space)
