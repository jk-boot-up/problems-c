# 834. Sum of Distances in Tree — v1: Search from every node

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sum-of-distances-in-tree/)

## Problem

A tree has `n` nodes. Return for every node the sum of its distances to all others.

**Example**
```
n = 6, edges = [[0,1],[0,2],[2,3],[2,4],[2,5]] → [8,12,6,10,10,10]
```

**Constraints**
* `1 <= n <= 3 * 10^4`

## Approach: Search from every node

> Run a breadth-first search from each node and add up the levels.

**Direct solution.** One search gives all distances from its start.

* Time: **O(n²)** — `n` searches.
* Space: **O(n)** — adjacency lists, queue and distances.

## Project layout

| Path | Contents |
|------|----------|
| `src/sum_of_distances.h` | Interface, with who frees what |
| `src/sum_of_distances.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_sum_of_distances.c` | Tests |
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

* [v2-move-the-root](../v2-move-the-root/README.md): Move the root (`O(n)` time, `O(n)` space)
