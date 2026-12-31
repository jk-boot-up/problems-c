# 715. Range Module — v2: Disjoint ranges in a sorted array

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/range-module/)

## Problem

Track half-open ranges of numbers: `addRange(l, r)` tracks `[l, r)`, `removeRange(l, r)` stops tracking it, and `queryRange(l, r)` returns whether every number in `[l, r)` is tracked.

**Example**
```
addRange(10, 20), removeRange(14, 16)
queryRange(10, 14) → true, queryRange(13, 15) → false, queryRange(16, 17) → true
```

**Constraints**
* `1 <= l < r <= 10^9`, up to `10^4` calls

## Approach: Disjoint ranges in a sorted array

> Keep merged ranges sorted by start; each operation touches only the neighbours it overlaps.

**Array in ascending order.** Binary searches find the ranges. The stored ranges never touch. *Query*: the range with the largest start at most `l` must reach to `r`. *Add*: extend `l` and `r` by the overlapping or touching ranges and replace all of them by one. *Remove*: cut off what sticks out on both sides and delete the rest.

* Time: **O(log n)** — for a query. Adding and removing also shift the ranges behind the change, up to n, which `memmove` does very fast.
* Space: **O(n)** — the ranges.

## Project layout

| Path | Contents |
|------|----------|
| `src/range_module.h` | Interface, with who frees what |
| `src/range_module.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_range_module.c` | Tests |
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

* [v1-list-of-ranges](../v1-list-of-ranges/README.md): List of ranges (`O(n)` time, `O(n)` space)
