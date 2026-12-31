# 918. Maximum Sum Circular Subarray — v1: All starts and lengths

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Kadane's Algorithm &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-sum-circular-subarray/)

## Problem

`nums` is a **circular** array (the end connects to the start). Return the maximum possible sum of a non-empty subarray, where each
element may be used at most once.

**Example 1**
```
Input:  nums = [5,-3,5]
Output: 10   ([5,5], wrapping around)
```

**Example 2**
```
Input:  nums = [-3,-2,-3]
Output: -2
```

**Constraints**
* `1 <= n <= 3 * 10^4`; `-3 * 10^4 <= nums[i] <= 3 * 10^4`

## Approach: All starts and lengths

> Begin at each number and go at most once around.

**Brute force.** The remainder `% n` continues at the front. A part may contain every number at most once, so its length ends at `n`.

* Time: **O(n²)** — `n` starts with `n` lengths.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_circular_subarray.h` | Interface, with who frees what |
| `src/maximum_circular_subarray.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_circular_subarray.c` | Tests |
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

* [v2-max-and-min-kadane](../v2-max-and-min-kadane/README.md): Max and min Kadane (`O(n)` time, `O(1)` space)
