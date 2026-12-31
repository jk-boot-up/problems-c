# 77. Combinations — v1: Filter all bit patterns

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/combinations/)

## Problem

Return all combinations of `k` numbers chosen from `1..n`, in any order.

**Example**
```
Input:  n = 4, k = 2
Output: [[1,2],[1,3],[1,4],[2,3],[2,4],[3,4]]
```

**Constraints**
* `1 <= n <= 20`; `1 <= k <= n`

## Approach: Filter all bit patterns

> Go through all subsets and keep those with k numbers.

**Subsets as numbers.** Each bit stands for one number, the highest bit for 1. Counting down produces the usual order. Patterns with a different number of ones are skipped.

* Time: **O(2ⁿ · n)** — all patterns are tested.
* Space: **O(k)** — one combination, besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/combinations.h` | Interface, with who frees what |
| `src/combinations.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_combinations.c` | Tests |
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

* [v2-backtracking-with-pruning](../v2-backtracking-with-pruning/README.md): Backtracking with pruning (`O(C(n, k) · k)` time, `O(k)` space)
