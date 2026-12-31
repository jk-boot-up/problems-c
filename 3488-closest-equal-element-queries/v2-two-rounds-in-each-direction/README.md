# 3488. Closest Equal Element Queries — v2: Two rounds in each direction

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/closest-equal-element-queries/)

## Problem

`nums` is circular. For each query index `q`, return the smallest distance to another index with the same value, or `-1` if there is none.

**Example**
```
[1,3,1,4,1,3,2], queries [0,3,5] → [2,-1,3]
[1,2,3,4], queries [0,1,2,3]     → [-1,-1,-1,-1]
```

**Constraints**
* up to `10^5` numbers and queries

## Approach: Two rounds in each direction

> Walk around the circle twice and remember where each value was seen last.

**Last occurrence.** Going through `2n` positions, the previous position with the same value is known from a map. Its distance counts for both indices, as the closest one before and after. If the distance is `n`, it is the same element again, so there is no other one.

* Time: **O(n + q)** — two rounds, then one lookup per query.
* Space: **O(n)** — map and distances.

## Project layout

| Path | Contents |
|------|----------|
| `src/closest_equal_element.h` | Interface, with who frees what |
| `src/closest_equal_element.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_closest_equal_element.c` | Tests |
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

* [v1-search-outwards](../v1-search-outwards/README.md): Search outwards (`O(q · n)` time, `O(1)` space)
