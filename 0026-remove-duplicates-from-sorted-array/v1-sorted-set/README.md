# 26. Remove Duplicates from Sorted Array — v1: Sorted set

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array / String &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/remove-duplicates-from-sorted-array/)

## Problem

`nums` is sorted in non-decreasing order. Remove the duplicates **in place** so each distinct value appears once, keeping
their relative order. Return `k`, the number of distinct values; the first `k` slots of `nums` must hold them.

**Example 1**
```
Input:  nums = [1,1,2]
Output: 2, nums = [1,2,_]
```

**Example 2**
```
Input:  nums = [0,0,1,1,1,2,2,3,3,4]
Output: 5, nums = [0,1,2,3,4,_,_,_,_,_]
```

**Constraints**
* `1 <= nums.length <= 3 * 10^4`
* `-100 <= nums[i] <= 100`, sorted non-decreasing

## Approach: Sorted set

> Collect the different numbers in a set and write them back.

**Use a collection.** A balanced search tree used as a set (here a treap) removes duplicates and keeps the order. It does not use that the input is already sorted.

* Time: **O(n log n)** — `n` insertions.
* Space: **O(n)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/remove_duplicates.h` | Interface, with who frees what |
| `src/remove_duplicates.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_remove_duplicates.c` | Tests |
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

* [v2-two-pointers](../v2-two-pointers/README.md): Two pointers (`O(n)` time, `O(1)` space)
