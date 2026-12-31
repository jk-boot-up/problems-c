# 2035. Partition Array Into Two Arrays to Minimize Sum Difference — v1: Choose n numbers directly

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/partition-array-into-two-arrays-to-minimize-sum-difference/)

## Problem

Divide the `2n` integers of `nums` into two arrays of length `n` so that the absolute difference of their sums is as small as possible. Return that difference.

**Example**
```
[3,9,7,3]        → 2
[-36,36]         → 72
[2,-1,0,4,-2,-9] → 0
```

**Constraints**
* `1 <= n <= 15`, `-10^7 <= nums[i] <= 10^7`

## Approach: Choose n numbers directly

> Go through the numbers and put each one in the first or the second array.

**Brute force.** Give each number a plus or minus sign, with exactly `n` of each. The difference is the absolute value of the signed sum.

* Time: **O(4^n)** — nearly all ways to choose half of 2n numbers.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_partition_difference.h` | Interface, with who frees what |
| `src/minimum_partition_difference.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_minimum_partition_difference.c` | Tests |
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

* [v2-meet-in-the-middle](../v2-meet-in-the-middle/README.md): Meet in the middle (`O(n · 2^n)` time, `O(2^n)` space)
