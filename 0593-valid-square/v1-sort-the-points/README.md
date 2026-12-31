# 593. Valid Square — v1: Sort the points

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/valid-square/)

## Problem

Four points are given in any order. Return whether they form a square with sides of positive length.

**Example**
```
[0,0], [1,1], [1,0], [0,1]   → true
[0,0], [1,1], [1,0], [0,12]  → false
[1,0], [-1,0], [0,1], [0,-1] → true
```

**Constraints**
* coordinates from `-10^4` to `10^4`

## Approach: Sort the points

> After sorting, it is known which points are neighbours.

**Fixed roles.** Sort by `x`, then by `y`. In a square, the first and the last point are opposite each other, and so are the two in the middle. All four sides must be equal and both diagonals too: a rhombus with equal diagonals is a square.

* Time: **O(1)** — sorting four points and six distances.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/valid_square.h` | Interface, with who frees what |
| `src/valid_square.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_valid_square.c` | Tests |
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

* [v2-six-squared-distances](../v2-six-squared-distances/README.md): Six squared distances (`O(1)` time, `O(1)` space)
