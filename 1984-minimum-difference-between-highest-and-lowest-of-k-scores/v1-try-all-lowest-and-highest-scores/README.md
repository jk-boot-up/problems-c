# 1984. Minimum Difference Between Highest and Lowest of K Scores — v1: Try all lowest and highest scores

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-difference-between-highest-and-lowest-of-k-scores/)

## Problem

Choose `k` scores so that the difference between the highest and the lowest of them is as small as possible. Return this difference.

**Example**
```
[90], k = 1      → 0
[9,4,1,7], k = 2 → 2
```

**Constraints**
* `1 <= k <= n <= 1000`

## Approach: Try all lowest and highest scores

> For each pair of scores, count how many scores lie between them.

**Brute force without sorting.** A range from `low` to `high` is possible if at least `k` scores lie in it. The smallest possible range is the answer.

* Time: **O(n³)** — all pairs, each with one counting pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_score_difference.h` | Interface, with who frees what |
| `src/minimum_score_difference.c` | Solution |
| `tests/test_minimum_score_difference.c` | Tests |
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

* [v2-neighbours-in-sorted-order](../v2-neighbours-in-sorted-order/README.md): Neighbours in sorted order (`O(n log n)` time, `O(n)` space)
