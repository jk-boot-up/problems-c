# 18. 4Sum — v1: Four loops and a set

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/4sum/)

## Problem

Return all unique quadruplets `[a, b, c, d]` from `nums` (distinct indices) whose sum equals `target`, in any order.

**Example**
```
nums = [1,0,-1,0,-2,2], target = 0 → [[-2,-1,1,2],[-2,0,0,2],[-1,0,0,1]]
nums = [2,2,2,2,2], target = 8      → [[2,2,2,2]]
```

**Constraints**
* `1 <= nums.length <= 200`; `-10^9 <= nums[i], target <= 10^9`

## Approach: Four loops and a set

> Test all groups of four numbers and remove duplicates.

**Brute force.** After sorting, equal groups look the same, so a set recognizes them. The sums need `long long`, since four large numbers exceed the range of `int`.

* Time: **O(n⁴)** — all groups of four.
* Space: **O(n + r)** — sorted copy and `r` different results in the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/four_sum.h` | Interface, with who frees what |
| `src/four_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_four_sum.c` | Tests |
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

* [v2-sort-two-loops-two-pointers](../v2-sort-two-loops-two-pointers/README.md): Sort + two loops + two pointers (`O(n³)` time, `O(log n)` space)
