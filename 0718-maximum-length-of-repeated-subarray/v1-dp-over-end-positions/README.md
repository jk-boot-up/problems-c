# 718. Maximum Length of Repeated Subarray — v1: DP over end positions

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-length-of-repeated-subarray/)

## Problem

Return the largest length of a subarray that occurs in both `nums1` and `nums2`.

**Example**
```
[1,2,3,2,1], [3,2,1,4,7] → 3   ([3,2,1])
[0,0,0,0,0], [0,0,0,0,0] → 5
```

**Constraints**
* `1 <= lengths <= 1000`, `0 <= values <= 100`

## Approach: DP over end positions

> The common ending at two positions is one longer than the one before both.

**Common suffixes.** `length[j]` is the length of the longest common part that ends at `nums1[i]` and `nums2[j]`: 0 if they differ, otherwise one more than for `i - 1` and `j - 1`. Going through `j` from the right allows a single row.

* Time: **O(m · n)** — all pairs of positions.
* Space: **O(n)** — one row.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_repeated_subarray.h` | Interface, with who frees what |
| `src/longest_repeated_subarray.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_repeated_subarray.c` | Tests |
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

* [v2-binary-search-with-rolling-hash](../v2-binary-search-with-rolling-hash/README.md): Binary search with rolling hash (`O((m + n) log min(m, n))` time, `O(m)` space)
