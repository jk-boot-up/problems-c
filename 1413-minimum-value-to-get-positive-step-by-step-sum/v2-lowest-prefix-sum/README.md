# 1413. Minimum Value to Get Positive Step by Step Sum — v2: Lowest prefix sum

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-value-to-get-positive-step-by-step-sum/)

## Problem

Starting from a positive `startValue`, add the numbers of `nums` one after another. Return the smallest start value for which the sum is never below 1.

**Example**
```
[-3,2,-3,4,2] → 5
[1,2]         → 1
[1,-2,-3]     → 5
```

**Constraints**
* `1 <= nums.length <= 100`

## Approach: Lowest prefix sum

> The start value only has to lift the lowest running sum up to 1.

**The deepest point decides.** Compute the running sum from 0 and its minimum `low` (including the 0 at the start). The start value must satisfy `start + low >= 1`, so it is `1 - low`.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_start_value.h` | Interface, with who frees what |
| `src/minimum_start_value.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_minimum_start_value.c` | Tests |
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

* [v1-try-start-values](../v1-try-start-values/README.md): Try start values (`O(n · V)` time, `O(1)` space)
