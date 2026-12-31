# 2529. Maximum Count of Positive Integer and Negative Integer — v2: Two borders by binary search

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-count-of-positive-integer-and-negative-integer/)

## Problem

`nums` is sorted in ascending order. Return the larger of the number of positive and the number of negative integers (0 is neither).

**Example**
```
[-2,-1,-1,1,2,3]   → 3
[-3,-2,-1,0,0,1,2] → 3
[5,20,66,1314]     → 4
```

**Constraints**
* `1 <= nums.length <= 2000`

## Approach: Two borders by binary search

> The first number that is not negative and the first positive one give both counts.

**Lower bound.** The index of the first element `>= 0` is the number of negative ones. The number of positive ones is `n` minus the index of the first element `>= 1`.

* Time: **O(log n)** — two binary searches.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/positive_negative_count.h` | Interface, with who frees what |
| `src/positive_negative_count.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_positive_negative_count.c` | Tests |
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

* [v1-count-in-one-pass](../v1-count-in-one-pass/README.md): Count in one pass (`O(n)` time, `O(1)` space)
