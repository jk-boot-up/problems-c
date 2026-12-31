# 164. Maximum Gap — v3: Buckets smaller than the gap

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-gap/)

## Problem

Return the largest difference between two neighbours in the sorted order of `nums`, or 0 for fewer than two elements. Linear time and space are required.

**Example**
```
[3,6,9,1] → 3
[10]      → 0
```

**Constraints**
* `1 <= nums.length <= 10^5`, `0 <= nums[i] <= 10^9`

## Approach: Buckets smaller than the gap

> With buckets of the average gap size, the largest gap never lies inside a bucket.

**Pigeonhole.** `n` numbers between `min` and `max` have a largest gap of at least `(max - min) / (n - 1)`. Choose this (rounded down, at least 1) as the bucket width. Numbers in the same bucket are closer than that or equal to at most width - 1 apart, so only gaps between buckets matter: store the minimum and maximum of each and compare the maximum of one with the minimum of the next non-empty one.

* Time: **O(n)** — one pass over the numbers, one over at most about 2n buckets.
* Space: **O(n)** — two values per bucket.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_gap.h` | Interface, with who frees what |
| `src/maximum_gap.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_gap.c` | Tests |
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

* [v1-sort-with-the-library](../v1-sort-with-the-library/README.md): Sort with the library (`O(n log n)` time, `O(n)` space)
* [v2-radix-sort](../v2-radix-sort/README.md): Radix sort (`O(n)` time, `O(n)` space)
