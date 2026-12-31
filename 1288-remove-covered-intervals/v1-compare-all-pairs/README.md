# 1288. Remove Covered Intervals — v1: Compare all pairs

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Intervals &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/remove-covered-intervals/)

## Problem

Interval `[a,b)` is covered by `[c,d)` if `c <= a` and `b <= d`. Remove all covered intervals and return how many are left. All intervals are different.

**Example**
```
[[1,4],[3,6],[2,8]] → 2
[[1,4],[2,3]]       → 1
```

**Constraints**
* `1 <= n <= 1000`

## Approach: Compare all pairs

> Look for a covering interval for each one.

**Brute force.** Since all intervals are different, two of them never cover each other.

* Time: **O(n²)** — all pairs.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/covered_intervals.h` | Interface, with who frees what |
| `src/covered_intervals.c` | Solution |
| `tests/test_covered_intervals.c` | Tests |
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

* [v2-sort-then-one-pass](../v2-sort-then-one-pass/README.md): Sort, then one pass (`O(n log n)` time, `O(n)` space)
