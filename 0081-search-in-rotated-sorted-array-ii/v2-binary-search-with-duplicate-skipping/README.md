# 81. Search in Rotated Sorted Array II — v2: Binary search with duplicate skipping

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/search-in-rotated-sorted-array-ii/)

## Problem

A sorted array, possibly with **duplicates**, was rotated. Return `true` if `target` is in it.

**Example**
```
nums = [2,5,6,0,0,1,2]: target 0 → true, target 3 → false
```

**Constraints**
* `1 <= nums.length <= 5000`

**Follow-up:** duplicates can make the worst case linear — why?

## Approach: Binary search with duplicate skipping

> Like the distinct version, but when lo, mid and hi are equal the sorted half is unknown, so shrink both ends.

**Pick the sorted half when possible.** If `nums[lo] == nums[mid] == nums[hi]`, either half could hold the rotation, so just move `lo++`,
`hi--`. Otherwise one half is sorted; check whether the target lies inside it, exactly as in the distinct version.

* Time: **O(n)** — worst case with many duplicates; O(log n) when values are distinct.
* Space: **O(1)** — indices.

## Project layout

| Path | Contents |
|------|----------|
| `src/search_rotated_array_ii.h` | Interface, with who frees what |
| `src/search_rotated_array_ii.c` | Solution |
| `tests/test_search_rotated_array_ii.c` | Tests |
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

* [v1-linear-search](../v1-linear-search/README.md): Linear search (`O(n)` time, `O(1)` space)
