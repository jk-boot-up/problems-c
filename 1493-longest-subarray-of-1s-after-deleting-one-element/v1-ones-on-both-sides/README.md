# 1493. Longest Subarray of 1's After Deleting One Element — v1: Ones on both sides

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/longest-subarray-of-1s-after-deleting-one-element/)

## Problem

Delete exactly one element from a binary array. Return the length of the longest non-empty subarray of only `1`s in the result (0 if none).

**Example**
```
[1,1,0,1] → 3,   [0,1,1,1,0,1,1,0,1] → 5,   [1,1,1] → 2
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: Ones on both sides

> Store the length of the run ending before and starting behind each index.

**Delete each number once.** If index `i` is deleted, the run ending at `i - 1` joins the run starting at `i + 1`. Both lengths come from one pass in each direction. This also covers an array of ones only, since one number must always be deleted.

* Time: **O(n)** — three passes.
* Space: **O(n)** — two arrays.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_subarray_after_deleting.h` | Interface, with who frees what |
| `src/longest_subarray_after_deleting.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_subarray_after_deleting.c` | Tests |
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

* [v2-sliding-window-with-one-zero](../v2-sliding-window-with-one-zero/README.md): Sliding window with one zero (`O(n)` time, `O(1)` space)
