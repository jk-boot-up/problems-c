# 835. Image Overlap — v1: Move cell by cell

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/image-overlap/)

## Problem

Two binary images have the size `n × n`. Move one of them by any number of cells in both directions, without rotating it; ones that leave the image disappear. Return the largest number of places where both images have a 1.

**Example**
```
[[1,1,0],[0,1,0],[0,1,0]], [[0,0,0],[0,1,1],[0,0,1]] → 3
[[0]], [[0]] → 0
```

**Constraints**
* `1 <= n <= 30`

## Approach: Move cell by cell

> Try each translation and compare every cell.

**Brute force.** For each translation, go through all cells that stay inside.

* Time: **O(n⁴)** — about `4n²` translations with up to `n²` cells.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/image_overlap.h` | Interface, with who frees what |
| `src/image_overlap.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_image_overlap.c` | Tests |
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

* [v2-count-the-difference-vectors](../v2-count-the-difference-vectors/README.md): Count the difference vectors (`O(n² + k₁ · k₂)` time, `O(n²)` space)
* [v3-rows-as-bitmasks](../v3-rows-as-bitmasks/README.md): Rows as bitmasks (`O(n³)` time, `O(n)` space)
