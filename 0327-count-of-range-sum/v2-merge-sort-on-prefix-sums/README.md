# 327. Count of Range Sum — v2: Merge sort on prefix sums

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Divide & Conquer &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-of-range-sum/)

## Problem

Return how many subarrays have a sum in `[lower, upper]`.

**Example**
```
[-2,5,-1], lower = -2, upper = 2 → 3   (-2, -1, and all three together)
[0], lower = 0, upper = 0        → 1
```

**Constraints**
* `1 <= nums.length <= 10^5`, values in the `int` range

## Approach: Merge sort on prefix sums

> While merging, count the pairs of prefix sums whose difference lies in the range.

**Pairs of prefix sums.** A subarray sum is `P[j] - P[i]` with `i < j`. Sort the prefix sums by merging. When both halves are sorted, all left ones still come from smaller indices. For the left ones in rising order, the right ones with a difference in the range form a window that only moves forward.

* Time: **O(n log n)** — linear counting and merging on each level.
* Space: **O(n)** — prefix sums and merge buffer.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_range_sums.h` | Interface, with who frees what |
| `src/count_range_sums.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_count_range_sums.c` | Tests |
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
