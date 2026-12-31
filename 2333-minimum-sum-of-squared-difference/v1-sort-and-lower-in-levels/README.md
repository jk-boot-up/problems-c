# 2333. Minimum Sum of Squared Difference — v1: Sort and lower in levels

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-sum-of-squared-difference/)

## Problem

Change elements of `nums1` by ±1 at most `k1` times and elements of `nums2` at most `k2` times. Return the smallest possible sum of `(nums1[i] - nums2[i])²`.

**Example**
```
[1,2,3,4], [2,10,20,19], k1 = 0, k2 = 0 → 579
[1,4,10,12], [5,8,6,9], k1 = 1, k2 = 1  → 43
```

**Constraints**
* `n <= 10^5`, values up to `10^5`, `k1, k2 <= 10^9`

## Approach: Sort and lower in levels

> Sort the differences and lower the whole group at the top to the next value.

**Water level.** The `w` largest differences have the same height. Lowering all of them to the next value costs `w` times the gap. If the budget is not enough, they end at two neighbouring heights.

* Time: **O(n log n)** — sorting; one step per element afterwards.
* Space: **O(n)** — the differences.

## Project layout

| Path | Contents |
|------|----------|
| `src/min_sum_squared_difference.h` | Interface, with who frees what |
| `src/min_sum_squared_difference.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_min_sum_squared_difference.c` | Tests |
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

* [v2-lower-the-largest-differences-in-buckets](../v2-lower-the-largest-differences-in-buckets/README.md): Lower the largest differences in buckets (`O(n + V)` time, `O(V)` space)
