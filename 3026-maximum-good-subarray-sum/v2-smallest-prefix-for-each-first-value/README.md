# 3026. Maximum Good Subarray Sum — v2: Smallest prefix for each first value

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-good-subarray-sum/)

## Problem

A subarray is good if its first and last element differ by exactly `k`. Return the largest sum of a good subarray, or 0 if there is none.

**Example**
```
[1,2,3,4,5,6], k = 1  → 11
[-1,3,2,4,5], k = 3   → 11
[-1,-2,-3,-4], k = 2  → -6
```

**Constraints**
* `2 <= nums.length <= 10^5`, `1 <= k <= 10^9`

## Approach: Smallest prefix for each first value

> For the last element x, the first one must be x - k or x + k; take the one with the smallest prefix sum.

**Hash map.** For each value, store the smallest prefix sum in front of one of its occurrences. The sum of a subarray is the prefix sum including the last element minus the one in front of the first. For every `x`, look up `x - k` and `x + k`, then store its own prefix.

* Time: **O(n)** — two lookups and one update per element.
* Space: **O(n)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/good_subarray_sum.h` | Interface, with who frees what |
| `src/good_subarray_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_good_subarray_sum.c` | Tests |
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

* [v1-all-pairs-of-ends](../v1-all-pairs-of-ends/README.md): All pairs of ends (`O(n²)` time, `O(1)` space)
