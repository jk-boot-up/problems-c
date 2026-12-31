# 2302. Count Subarrays With Score Less Than K — v2: Shrink while the score is too high

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-subarrays-with-score-less-than-k/)

## Problem

The score of a subarray is its sum times its length. Return the number of subarrays with a score strictly less than `k`.

**Example**
```
[2,1,4,3,5], k = 10 → 6
[1,1,1], k = 5      → 5
```

**Constraints**
* `1 <= nums.length <= 10^5`, `1 <= k <= 10^15`

## Approach: Shrink while the score is too high

> All numbers are positive, so a shorter window always has a lower score.

**Longest valid window for each end.** Add the number at the right end, then remove numbers on the left while the score is at least `k`. Every start inside the window gives a valid subarray with this end, so add the window length.

* Time: **O(n)** — each number enters and leaves at most once.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/score_below_k.h` | Interface, with who frees what |
| `src/score_below_k.c` | Solution |
| `tests/test_score_below_k.c` | Tests |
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

* [v1-prefix-sums-and-binary-search](../v1-prefix-sums-and-binary-search/README.md): Prefix sums and binary search (`O(n log n)` time, `O(n)` space)
