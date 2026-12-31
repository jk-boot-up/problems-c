# 152. Maximum Product Subarray — v2: Max and min running products

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-product-subarray/)

## Problem

Return the largest product of a contiguous non-empty subarray of `nums` (it fits in 32 bits).

**Example**
```
[2,3,-2,4] → 6,   [-2,0,-1] → 0,   [-2,3,-4] → 24
```

**Constraints**
* `1 <= nums.length <= 2 * 10^4`; `-10 <= nums[i] <= 10`

## Approach: Max and min running products

> Track both the largest and smallest product ending here: a negative number swaps their roles.

**Kadane with two values.** `hi` and `lo` are the largest and smallest products of a subarray ending at `i`. For a negative `x`, swap
them first. Then `hi = max(x, hi·x)`, `lo = min(x, lo·x)`, and track the best `hi`.

* Time: **O(n)** — one pass.
* Space: **O(1)** — three numbers.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_product_subarray.h` | Interface, with who frees what |
| `src/maximum_product_subarray.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_product_subarray.c` | Tests |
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

* [v1-all-subarrays](../v1-all-subarrays/README.md): All subarrays (`O(n²)` time, `O(1)` space)
