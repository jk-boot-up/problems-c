# 3487. Maximum Unique Subarray Sum After Deletion — v1: Sort and go down

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-unique-subarray-sum-after-deletion/)

## Problem

Delete any numbers of the array, but not all. Then choose a subarray in which all values are different. Return its largest possible sum.

**Example**
```
[1,2,3,4,5]         → 15
[1,1,0,1,1]         → 1
[1,2,-1,-2,1,0,-1]  → 3
```

**Constraints**
* up to `100` numbers from `-100` to `100`

## Approach: Sort and go down

> In sorted order, equal numbers are neighbours.

**From the largest number down.** Always take the first one. Then add each further number as long as it is positive, and skip it if it equals the one before.

* Time: **O(n log n)** — sorting.
* Space: **O(n)** — the sorted copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/unique_subarray_sum.h` | Interface, with who frees what |
| `src/unique_subarray_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_unique_subarray_sum.c` | Tests |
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

* [v2-sum-of-different-positive-numbers](../v2-sum-of-different-positive-numbers/README.md): Sum of different positive numbers (`O(n)` time, `O(1)` space)
