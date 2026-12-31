# 475. Heaters — v2: Binary search per house

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/heaters/)

## Problem

All heaters share one warming radius. Given the positions of `houses` and `heaters` on a line, return the smallest radius that warms every house.

**Example**
```
houses = [1,2,3],   heaters = [2]    → 1
houses = [1,2,3,4], heaters = [1,4]  → 1
houses = [1,5],     heaters = [2]    → 3
```

**Constraints**
* up to `3 * 10^4` houses and heaters

## Approach: Binary search per house

> Sort only the heaters and look up the neighbours of each house.

**Closest neighbours.** A binary search gives the position where the house would be inserted among the sorted heaters. Only the heaters just before and after it matter.

* Time: **O((m + n) log n)** — sorting the heaters and one search per house.
* Space: **O(1)** — besides sorting.

## Project layout

| Path | Contents |
|------|----------|
| `src/heaters.h` | Interface, with who frees what |
| `src/heaters.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_heaters.c` | Tests |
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

* [v1-check-every-heater-for-every-house](../v1-check-every-heater-for-every-house/README.md): Check every heater for every house (`O(m · n)` time, `O(1)` space)
* [v3-sort-and-move-together](../v3-sort-and-move-together/README.md): Sort and move together (`O(m log m + n log n)` time, `O(1)` space)
