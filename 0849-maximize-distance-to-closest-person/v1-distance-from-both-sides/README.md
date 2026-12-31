# 849. Maximize Distance to Closest Person — v1: Distance from both sides

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximize-distance-to-closest-person/)

## Problem

`seats[i]` is 1 if taken, 0 if empty. At least one seat is taken and one is empty. Choose an empty seat with the largest distance to the closest person and return that distance.

**Example**
```
[1,0,0,0,1,0,1] → 2
[1,0,0,0]       → 3
[0,1]           → 1
```

**Constraints**
* `2 <= seats.length <= 2 * 10^4`

## Approach: Distance from both sides

> Fill the distance to the nearest person on the left and on the right for every seat.

**Two arrays.** One pass from the left and one from the right compute the distance to the nearest person on each side. For an empty seat the smaller one counts; the answer is the largest of these.

* Time: **O(n)** — three passes.
* Space: **O(n)** — two arrays.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximize_distance.h` | Interface, with who frees what |
| `src/maximize_distance.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximize_distance.c` | Tests |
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

* [v2-measure-the-gaps](../v2-measure-the-gaps/README.md): Measure the gaps (`O(n)` time, `O(1)` space)
