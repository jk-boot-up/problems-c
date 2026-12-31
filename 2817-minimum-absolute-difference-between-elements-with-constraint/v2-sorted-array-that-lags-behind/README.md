# 2817. Minimum Absolute Difference Between Elements With Constraint — v2: Sorted array that lags behind

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-absolute-difference-between-elements-with-constraint/)

## Problem

Return the smallest absolute difference between two elements of `nums` whose indices are at least `x` apart.

**Example**
```
[4,3,2,4], x = 2     → 0
[5,3,2,10,15], x = 1 → 1
[1,2,3,4], x = 3     → 3
```

**Constraints**
* `1 <= nums.length <= 10^5`, `0 <= x < nums.length`

## Approach: Sorted array that lags behind

> Only add an element to a sorted array once it is x positions back, then look up its nearest values.

**Delayed insertion.** When index `i` is handled, the sorted array holds exactly the values at indices up to `i - x`: all allowed partners on the left. The closest one is either the largest value `<= nums[i]` or the smallest `>= nums[i]`; a binary search finds both.

* Time: **O(n²)** — an insertion shifts up to n values, which `memmove` does very fast; the searches take only O(n log n).
* Space: **O(n)** — the sorted array.

## Project layout

| Path | Contents |
|------|----------|
| `src/min_difference_with_distance.h` | Interface, with who frees what |
| `src/min_difference_with_distance.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_min_difference_with_distance.c` | Tests |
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

* [v1-all-pairs](../v1-all-pairs/README.md): All pairs (`O(n²)` time, `O(1)` space)
