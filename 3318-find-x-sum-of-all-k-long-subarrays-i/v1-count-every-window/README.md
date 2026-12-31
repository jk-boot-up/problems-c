# 3318. Find X-Sum of All K-Long Subarrays I — v1: Count every window

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-x-sum-of-all-k-long-subarrays-i/)

## Problem

For the x-sum of an array, keep only all occurrences of its `x` most frequent values (for equal counts, the larger value is more important) and add them up. Return the x-sum of every subarray of length `k`.

**Example**
```
[1,1,2,2,3,4,2,3], k = 6, x = 2 → [6,10,12]
[3,8,7,8,7,5], k = 2, x = 2     → [11,15,15,15,12]
```

**Constraints**
* `1 <= n <= 50`, values up to `50`, `1 <= x <= k <= n`

## Approach: Count every window

> Count and sort the values of each window from the beginning.

**Direct simulation.** Values are at most 50, so an array counts them. Then take the most important value `x` times.

* Time: **O(n · (k + 50 · x))** — each window is counted, and the maximum is searched `x` times.
* Space: **O(1)** — 51 counters per window.

## Project layout

| Path | Contents |
|------|----------|
| `src/window_x_sum.h` | Interface, with who frees what |
| `src/window_x_sum.c` | Solution |
| `tests/test_window_x_sum.c` | Tests |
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

* [v2-two-sorted-arrays](../v2-two-sorted-arrays/README.md): Two sorted arrays (`O(n · k)` time, `O(k)` space)
