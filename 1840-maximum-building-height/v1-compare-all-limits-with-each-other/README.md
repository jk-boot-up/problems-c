# 1840. Maximum Building Height — v1: Compare all limits with each other

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-building-height/)

## Problem

Buildings `1 … n` stand in a row. Building 1 has height 0, neighbouring heights differ by at most 1, and `restrictions[i] = [id, maxHeight]` limits single buildings. Return the largest possible height of the tallest building.

**Example**
```
n = 5, restrictions = [[2,1],[4,1]]                 → 2
n = 6, restrictions = []                            → 5
n = 10, restrictions = [[5,3],[2,5],[7,4],[10,3]]   → 5
```

**Constraints**
* `2 <= n <= 10^9`, up to `10^5` restrictions

## Approach: Compare all limits with each other

> The real limit of a building is the smallest value of any limit plus the distance to it.

**Direct formula.** For every restricted building, take the minimum of `height + distance` over all restrictions. Then compute the peaks between neighbours in the sorted order.

* Time: **O(r²)** — all pairs of the `r` restrictions.
* Space: **O(r)** — the real limits.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_building_height.h` | Interface, with who frees what |
| `src/maximum_building_height.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_building_height.c` | Tests |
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

* [v2-two-passes-over-the-limits](../v2-two-passes-over-the-limits/README.md): Two passes over the limits (`O(r log r)` time, `O(r)` space)
