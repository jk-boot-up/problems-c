# 34. Find First and Last Position of Element in Sorted Array — v2: Two lower bounds

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-first-and-last-position-of-element-in-sorted-array/)

## Problem

Given a sorted array `nums`, return the first and last index of `target` as `[first, last]`, or `[-1, -1]` if it is absent. Run in
O(log n).

**Example**
```
nums = [5,7,7,8,8,10]:  target 8 → [3,4],  target 6 → [-1,-1]
```

**Constraints**
* `0 <= nums.length <= 10^5`; sorted non-decreasing.

## Approach: Two lower bounds

> Two lower-bound searches: the first index ≥ target, and the first index ≥ target + 1.

**Lower bound twice.** `lower(x)` is the first index whose value is `>= x`. Then `first = lower(target)`; if it is out of range or not
equal to the target, return `[-1, -1]`. Otherwise `last = lower(target + 1) - 1`.

* Time: **O(log n)** — two binary searches.
* Space: **O(1)** — a few indices.

## Project layout

| Path | Contents |
|------|----------|
| `src/first_and_last_position.h` | Interface, with who frees what |
| `src/first_and_last_position.c` | Solution |
| `tests/test_first_and_last_position.c` | Tests |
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

* [v1-one-pass](../v1-one-pass/README.md): One pass (`O(n)` time, `O(1)` space)
