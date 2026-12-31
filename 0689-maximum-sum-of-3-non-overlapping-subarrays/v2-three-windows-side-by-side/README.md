# 689. Maximum Sum of 3 Non-Overlapping Subarrays — v2: Three windows side by side

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-sum-of-3-non-overlapping-subarrays/)

## Problem

Find three non-overlapping subarrays of length `k` with the largest total sum and return their start indices. For equal sums, return the lexicographically smallest answer.

**Example**
```
[1,2,1,2,6,7,5,1], k = 2   → [0,3,5]
[1,2,1,2,1,2,1,2,1], k = 2 → [0,2,4]
```

**Constraints**
* `1 <= k <= n / 3`

## Approach: Three windows side by side

> Slide three neighbouring windows and remember the best one, best two and best three.

**Best so far in three stages.** Window A runs at the front, B directly behind, C behind B. At each step: update the best single window with A, the best pair with `best single + B`, and the best triple with `best pair + C`. Strict comparisons keep the earliest indices in case of ties.

* Time: **O(n)** — one pass, three window sums.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/three_subarrays.h` | Interface, with who frees what |
| `src/three_subarrays.c` | Solution |
| `tests/test_three_subarrays.c` | Tests |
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

* [v1-best-window-on-the-left-and-right](../v1-best-window-on-the-left-and-right/README.md): Best window on the left and right (`O(n)` time, `O(n)` space)
