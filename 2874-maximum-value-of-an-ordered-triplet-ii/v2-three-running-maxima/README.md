# 2874. Maximum Value of an Ordered Triplet II — v2: Three running maxima

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-value-of-an-ordered-triplet-ii/)

## Problem

Return the largest value of `(nums[i] - nums[j]) * nums[k]` for `i < j < k`, or 0 if all are negative.

**Example**
```
[12,6,1,2,7]   → 77
[1,10,3,4,19]  → 133
[1,2,3]        → 0
```

**Constraints**
* `3 <= nums.length <= 10^5`, `1 <= nums[i] <= 10^6`

## Approach: Three running maxima

> Treat each element as k, then as j, then as i, using the best values before it.

**Update in reverse order.** Keep the largest element and the largest difference `nums[i] - nums[j]` so far. For each `x`: as the third element, it gives `difference · x`; as the second one, it may improve the difference; as the first one, the maximum. This order ensures that the indices are different.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/ordered_triplet_value.h` | Interface, with who frees what |
| `src/ordered_triplet_value.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_ordered_triplet_value.c` | Tests |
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

* [v1-maxima-on-both-sides](../v1-maxima-on-both-sides/README.md): Maxima on both sides (`O(n)` time, `O(n)` space)
