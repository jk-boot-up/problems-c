# 1334. Find the City With the Smallest Number of Neighbors at a Threshold Distance — v2: Floyd–Warshall

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Shortest Path &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-city-with-the-smallest-number-of-neighbors-at-a-threshold-distance/)

## Problem

The cities `0 … n-1` are connected by roads with lengths. Return the city from which the fewest other cities can be reached within `distanceThreshold`; on a tie, the largest number.

**Example**
```
n = 4, [[0,1,3],[1,2,1],[1,3,4],[2,3,1]], threshold 4 → 3
```

**Constraints**
* `2 <= n <= 100`

## Approach: Floyd–Warshall

> Compute all distances by allowing one more intermediate city at a time.

**All pairs.** After step `k`, `d[i][j]` is the shortest way that uses only the cities `0 … k` in between. A new way consists of `i → k` and `k → j`. Afterwards, count the entries of each row within the threshold; `<=` keeps the largest number on ties.

* Time: **O(n³)** — three loops.
* Space: **O(n²)** — the distances.

## Project layout

| Path | Contents |
|------|----------|
| `src/city_with_fewest_neighbors.h` | Interface, with who frees what |
| `src/city_with_fewest_neighbors.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_city_with_fewest_neighbors.c` | Tests |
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

* [v1-dijkstra-from-each-city](../v1-dijkstra-from-each-city/README.md): Dijkstra from each city (`O(n · m · log n)` time, `O(n + m)` space)
