# 213. House Robber II — v1: Recursion for both rows

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/house-robber-ii/)

## Problem

Same as House Robber, but the houses are arranged in a **circle**: the first and last houses are neighbours. Return the maximum amount.

**Example**
```
[2,3,2] → 3,   [1,2,3,1] → 4,   [1,2,3] → 3
```

**Constraints**
* `1 <= nums.length <= 100`

## Approach: Recursion for both rows

> Leave out one end, then decide for each house whether to rob it.

**Direct translation.** The first and the last house are neighbours, so one of them stays untouched. Solve the row without the last and the row without the first house. In a row, the best is either robbing this house and skipping the next one, or going on.

* Time: **O(2ⁿ)** — two calls per house.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/house_robber_ii.h` | Interface, with who frees what |
| `src/house_robber_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_house_robber_ii.c` | Tests |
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

* [v2-two-linear-passes](../v2-two-linear-passes/README.md): Two linear passes (`O(n)` time, `O(1)` space)
