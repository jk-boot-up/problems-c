# 84. Largest Rectangle in Histogram — v2: Monotonic stack

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/largest-rectangle-in-histogram/)

## Problem

Bars of width 1 have heights `heights[i]`. Return the area of the largest rectangle that fits inside the histogram.

**Example**
```
[2,1,5,6,2,3] → 10   (heights 5 and 6, width 2)
[2,4]         → 4
```

**Constraints**
* `1 <= heights.length <= 10^5`; `0 <= heights[i] <= 10^4`

## Approach: Monotonic stack

> A monotonic stack of increasing bars; when a shorter bar arrives, each popped bar's widest rectangle is known.

**Increasing stack.** Push indices while heights increase. When `heights[i]` is lower than the top, pop the top bar: its rectangle can
extend right up to `i - 1` and left past the new top, so `width = i - newTop - 1`. A final height-0 sentinel flushes the stack.

* Time: **O(n)** — each bar is pushed and popped once.
* Space: **O(n)** — the stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/largest_rectangle_histogram.h` | Interface, with who frees what |
| `src/largest_rectangle_histogram.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_largest_rectangle_histogram.c` | Tests |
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

* [v1-extend-from-each-bar](../v1-extend-from-each-bar/README.md): Extend from each bar (`O(n²)` time, `O(1)` space)
