# 2104. Sum of Subarray Ranges — v1: Extend every subarray

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Monotonic Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sum-of-subarray-ranges/)

## Problem

The range of a subarray is its largest minus its smallest element. Return the sum of the ranges of all subarrays.

**Example**
```
[1,2,3]        → 4
[1,3,3]        → 4
[4,-2,-3,4,1]  → 59
```

**Constraints**
* `1 <= nums.length <= 1000`

## Approach: Extend every subarray

> Keep the maximum and minimum while extending to the right.

**Two loops.** For each start, the maximum and minimum are updated with every new element. Fast enough for 1000 elements.

* Time: **O(n²)** — all subarrays.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/sum_of_subarray_ranges.h` | Interface, with who frees what |
| `src/sum_of_subarray_ranges.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_sum_of_subarray_ranges.c` | Tests |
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

* [v2-contribution-as-maximum-and-minimum](../v2-contribution-as-maximum-and-minimum/README.md): Contribution as maximum and minimum (`O(n)` time, `O(n)` space)
