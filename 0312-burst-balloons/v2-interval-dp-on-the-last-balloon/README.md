# 312. Burst Balloons — v2: Interval DP on the last balloon

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/burst-balloons/)

## Problem

Bursting balloon `i` earns `nums[left] * nums[i] * nums[right]`, where `left` and `right` are its current neighbours (out of range counts
as 1). Burst all balloons to collect the maximum total.

**Example**
```
[3,1,5,8] → 167   (3·1·5 + 3·5·8 + 1·3·8 + 1·8·1)
[1,5]     → 10
```

**Constraints**
* `1 <= n <= 300`; `0 <= nums[i] <= 100`

## Approach: Interval DP on the last balloon

> Think about the LAST balloon burst in an interval: its neighbours are then the interval's fixed boundaries.

**Interval DP.** Pad with 1s: `a = [1, nums…, 1]`. `dp[l][r]` = best coins from bursting everything strictly between `l` and `r`. If `k`
is the last one burst there, its neighbours are `a[l]` and `a[r]`: `dp[l][r] = max(dp[l][k] + a[l]·a[k]·a[r] + dp[k][r])`. Fill by
increasing gap.

* Time: **O(n³)** — n² intervals × n choices of k.
* Space: **O(n²)** — the table.

## Project layout

| Path | Contents |
|------|----------|
| `src/burst_balloons.h` | Interface, with who frees what |
| `src/burst_balloons.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_burst_balloons.c` | Tests |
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

* [v1-try-all-orders](../v1-try-all-orders/README.md): Try all orders (`O(n! · n)` time, `O(n²)` space)
