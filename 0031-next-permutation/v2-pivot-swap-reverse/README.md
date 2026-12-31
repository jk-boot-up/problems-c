# 31. Next Permutation — v2: Pivot, swap, reverse

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/next-permutation/)

## Problem

Rearrange `nums` **in place** into the next lexicographically greater permutation. If it is the largest permutation, rearrange it
into the smallest (ascending) one.

**Example**
```
[1,2,3] → [1,3,2],   [3,2,1] → [1,2,3],   [1,1,5] → [1,5,1]
```

**Constraints**
* `1 <= nums.length <= 100`

## Approach: Pivot, swap, reverse

> Find the rightmost ascent, swap its left value with the next larger value to its right, then reverse the tail.

**Three steps.** (1) From the right, find the first `i` with `nums[i] < nums[i+1]` (the pivot); the tail after it is non-increasing.
(2) If found, swap `nums[i]` with the rightmost value in the tail that is larger than it. (3) Reverse the tail, making it ascending.

* Time: **O(n)** — at most three linear scans.
* Space: **O(1)** — in place.

## Project layout

| Path | Contents |
|------|----------|
| `src/next_permutation.h` | Interface, with who frees what |
| `src/next_permutation.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_next_permutation.c` | Tests |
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

* [v1-search-the-last-possible-improvement](../v1-search-the-last-possible-improvement/README.md): Search the last possible improvement (`O(n²)` time, `O(1)` space)
