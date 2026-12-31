# 836. Rectangle Overlap — v2: Overlap in both directions

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/rectangle-overlap/)

## Problem

A rectangle is `[x1, y1, x2, y2]` with the lower left and the upper right corner. Return whether the two rectangles share a positive area.

**Example**
```
[0,0,2,2], [1,1,3,3] → true
[0,0,1,1], [1,0,2,1] → false   (only an edge)
[0,0,1,1], [2,2,3,3] → false
```

**Constraints**
* coordinates from `-10^9` to `10^9`

## Approach: Overlap in both directions

> Rectangles overlap exactly if their projections on both axes overlap.

**Two intervals.** On the x axis, `[a1, a2]` and `[b1, b2]` overlap if each begins before the other ends: `a1 < b2` and `b1 < a2`. The same must hold for y. The comparison is strict, since touching is not enough.

* Time: **O(1)** — four comparisons.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/rectangle_overlap.h` | Interface, with who frees what |
| `src/rectangle_overlap.c` | Solution |
| `tests/test_rectangle_overlap.c` | Tests |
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

* [v1-compute-the-common-rectangle](../v1-compute-the-common-rectangle/README.md): Compute the common rectangle (`O(1)` time, `O(1)` space)
