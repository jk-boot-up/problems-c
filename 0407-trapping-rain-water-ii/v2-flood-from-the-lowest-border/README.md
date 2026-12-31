# 407. Trapping Rain Water II — v2: Flood from the lowest border

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Heap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/trapping-rain-water-ii/)

## Problem

`heightMap[r][c]` is the height of a cell in a grid. Return how much water it can hold after rain.

**Example**
```
[[1,4,3,1,3,2],[3,2,1,3,2,4],[2,3,3,2,3,1]]                        → 4
[[3,3,3,3,3],[3,2,2,2,3],[3,2,1,2,3],[3,2,2,2,3],[3,3,3,3,3]]      → 10
```

**Constraints**
* `1 <= m, n <= 200`

## Approach: Flood from the lowest border

> Water can only escape over the border, so close in from the outside, always from the lowest wall.

**Shrinking wall.** Put all border cells into a min-heap. Take the lowest wall `h`; everything outside it is at least as high. For each unvisited neighbour, water rises to `h`, so it holds `max(0, h - height)`.
The neighbour joins the wall with level `max(h, height)`.

* Time: **O(m · n · log(m · n))** — each cell enters the heap once.
* Space: **O(m · n)** — heap and visited marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/trapping_rain_water_ii.h` | Interface, with who frees what |
| `src/trapping_rain_water_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_trapping_rain_water_ii.c` | Tests |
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

* [v1-lower-the-level-until-stable](../v1-lower-the-level-until-stable/README.md): Lower the level until stable (`O((m · n)²)` time, `O(m · n)` space)
