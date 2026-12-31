# 47. Permutations II — v1: Sorted backtracking with used flags

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/permutations-ii/)

## Problem

`nums` may contain duplicates. Return all **unique** permutations, in any order.

**Example**
```
[1,1,2] → [[1,1,2],[1,2,1],[2,1,1]]
```

**Constraints**
* `1 <= nums.length <= 8`

## Approach: Sorted backtracking with used flags

> Sort, and only use a duplicate value when its earlier twin is already in the path, so equal values keep a fixed order.

**Order equal values.** Sort. Skip `nums[i]` if it is used, or if `nums[i] == nums[i-1]` and `nums[i-1]` is **not** used: that forces
equal values to be placed left to right, so each distinct arrangement appears once.

* Time: **O(n · n!)** — at most n! permutations, each copied in O(n).
* Space: **O(n)** — flags and recursion.

## Project layout

| Path | Contents |
|------|----------|
| `src/permutations_ii.h` | Interface, with who frees what |
| `src/permutations_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_permutations_ii.c` | Tests |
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

* [v2-next-permutation](../v2-next-permutation/README.md): Next permutation (`O(n · r)` time, `O(1)` space)
