# 778. Swim in Rising Water — v3: Min-heap on path maximum

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Graph General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/swim-in-rising-water/)

## Problem

`grid[i][j]` is the elevation of a cell in an `n × n` grid. At time `t` the water level is `t`, and you can swim between adjacent cells whose
elevations are both at most `t`. Return the least time to go from the top-left to the bottom-right.

**Example**
```
[[0,2],[1,3]] → 3
```

**Constraints**
* `1 <= n <= 50`; values are a permutation of `0 .. n²-1`.

## Approach: Min-heap on path maximum

> Dijkstra where a path's cost is its highest cell: always expand the lowest reachable cell next.

**Minimax Dijkstra.** A path's cost is the maximum elevation on it. Pop the cell with the smallest current maximum from a heap, push its
unvisited neighbours with cost `max(current, elevation)`. The first time the target is popped, its cost is the answer.

* Time: **O(n² log n)** — each cell is pushed once into a heap of size up to n².
* Space: **O(n²)** — visited grid and heap.

## Project layout

| Path | Contents |
|------|----------|
| `src/swim_in_rising_water.h` | Interface, with who frees what |
| `src/swim_in_rising_water.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_swim_in_rising_water.c` | Tests |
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

* [v1-try-every-water-level](../v1-try-every-water-level/README.md): Try every water level (`O(n⁴)` time, `O(n²)` space)
* [v2-join-cells-as-the-water-rises](../v2-join-cells-as-the-water-rises/README.md): Join cells as the water rises (`O(n² · α(n))` time, `O(n²)` space)
