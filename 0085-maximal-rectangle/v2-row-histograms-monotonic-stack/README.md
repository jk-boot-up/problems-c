# 85. Maximal Rectangle — v2: Row histograms + monotonic stack

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximal-rectangle/)

## Problem

Given a binary matrix of `'0'` and `'1'`, return the area of the largest rectangle containing only `'1'`s.

**Example**
```
1 0 1 0 0
1 0 1 1 1
1 1 1 1 1
1 0 0 1 0   → 6
```

**Constraints**
* `1 <= rows, cols <= 200`

## Approach: Row histograms + monotonic stack

> Each row turns the matrix above it into a histogram; reuse the largest-rectangle-in-histogram stack per row.

**Histogram per row.** `heights[c]` counts consecutive `'1'`s ending at the current row in column `c` (reset to 0 on `'0'`). After each
row, the largest rectangle in that histogram is the best rectangle whose bottom edge is this row.

* Time: **O(m·n)** — each row costs O(n) for the stack.
* Space: **O(n)** — the heights and the stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximal_rectangle.h` | Interface, with who frees what |
| `src/maximal_rectangle.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximal_rectangle.c` | Tests |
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

* [v1-widths-from-the-right](../v1-widths-from-the-right/README.md): Widths from the right (`O(m² · n)` time, `O(m · n)` space)
