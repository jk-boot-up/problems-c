# 1791. Find Center of Star Graph — v1: Count the edges of each node

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Graph &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-center-of-star-graph/)

## Problem

An undirected **star** graph has one centre connected to every other node, and no other edges. Given its edges, return the centre.

**Example**
```
[[1,2],[2,3],[4,2]]       → 2
[[1,2],[5,1],[1,3],[1,4]] → 1
```

**Constraints**
* `3 <= n <= 10^5`; the input is a valid star

## Approach: Count the edges of each node

> Only the center belongs to all edges.

**Degrees.** The graph has `n - 1` edges, and the center is part of each. All other nodes have one edge.

* Time: **O(n)** — one pass over the edges.
* Space: **O(n)** — the counters.

## Project layout

| Path | Contents |
|------|----------|
| `src/find_center_of_star.h` | Interface, with who frees what |
| `src/find_center_of_star.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_find_center_of_star.c` | Tests |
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

* [v2-compare-two-edges](../v2-compare-two-edges/README.md): Compare two edges (`O(1)` time, `O(1)` space)
