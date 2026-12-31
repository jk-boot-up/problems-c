# 216. Combination Sum III — v1: Test all bit patterns

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/combination-sum-iii/)

## Problem

Find all combinations of `k` **distinct** digits from `1` to `9` that add up to `n`. Return each combination once, in any order.

**Example**
```
k = 3, n = 7 → [[1,2,4]]
k = 3, n = 9 → [[1,2,6],[1,3,5],[2,3,4]]
k = 4, n = 1 → []
```

**Constraints**
* `2 <= k <= 9`, `1 <= n <= 60`

## Approach: Test all bit patterns

> The digits 1 to 9 have only 512 subsets.

**Brute force.** The highest of nine bits stands for 1. Counting down then delivers the combinations in the usual order. Keep a pattern if it has `k` ones and its digits have the sum `n`.

* Time: **O(2⁹ · 9)** — a fixed number of steps for nine digits.
* Space: **O(1)** — at most nine digits, besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/combination_sum_iii.h` | Interface, with who frees what |
| `src/combination_sum_iii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_combination_sum_iii.c` | Tests |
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

* [v2-backtracking-over-digits-1-9](../v2-backtracking-over-digits-1-9/README.md): Backtracking over digits 1–9 (`O(C(9, k) · k)` time, `O(k)` space)
