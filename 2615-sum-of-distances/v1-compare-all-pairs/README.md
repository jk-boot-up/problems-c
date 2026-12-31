# 2615. Sum of Distances — v1: Compare all pairs

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sum-of-distances/)

## Problem

For each index `i`, return the sum of `|i - j|` over all other indices `j` with `nums[j] == nums[i]`.

**Example**
```
[1,3,1,1,2] → [5,0,3,4,0]
[0,5,3]     → [0,0,0]
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: Compare all pairs

> Add the distance for every pair of equal elements.

**Brute force.** Each pair adds its distance to both elements.

* Time: **O(n²)** — all pairs.
* Space: **O(n)** — the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/sum_of_distances.h` | Interface, with who frees what |
| `src/sum_of_distances.c` | Solution |
| `tests/test_sum_of_distances.c` | Tests |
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

* [v2-running-count-and-sum-per-value](../v2-running-count-and-sum-per-value/README.md): Running count and sum per value (`O(n)` time, `O(n)` space)
