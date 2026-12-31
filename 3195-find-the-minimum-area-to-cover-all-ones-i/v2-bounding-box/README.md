# 3195. Find the Minimum Area to Cover All Ones I — v2: Bounding box

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-minimum-area-to-cover-all-ones-i/)

## Problem

Return the smallest area of a rectangle with horizontal and vertical sides that contains all ones of the binary grid. There is at least one 1.

**Example**
```
[[0,1,0],[1,0,1]] → 6
[[1,0],[0,0]]     → 1
```

**Constraints**
* up to `1000 × 1000` cells

## Approach: Bounding box

> The rectangle is determined by the first and last row and column with a one.

**Minimum and maximum.** Each side must reach the outermost one in its direction, and this is also enough. Update four borders at every 1.

* Time: **O(m · n)** — each cell once.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/area_covering_ones.h` | Interface, with who frees what |
| `src/area_covering_ones.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_area_covering_ones.c` | Tests |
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

* [v1-remove-empty-border-lines](../v1-remove-empty-border-lines/README.md): Remove empty border lines (`O(m · n)` time, `O(1)` space)
