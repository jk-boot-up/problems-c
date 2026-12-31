# 310. Minimum Height Trees — v2: Peel leaves to the centre

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-height-trees/)

## Problem

A tree with `n` nodes can be rooted at any node. Return all roots that give the smallest height.

**Example**
```
n = 4, [[1,0],[1,2],[1,3]]             → [1]
n = 6, [[3,0],[3,1],[3,2],[3,4],[5,4]] → [3,4]
```

**Constraints**
* `1 <= n <= 2 * 10^4`

## Approach: Peel leaves to the centre

> Remove all leaves layer by layer; the last one or two nodes are the middle of the longest path.

**The centre of the tree.** The best root lies in the middle of the longest path, so there are one or two. Removing all current leaves shortens this path by one at both ends. Repeat until at most two nodes remain.

* Time: **O(n)** — each node is removed once.
* Space: **O(n)** — neighbour lists and degrees.

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_height_trees.h` | Interface, with who frees what |
| `src/minimum_height_trees.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_minimum_height_trees.c` | Tests |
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

* [v1-measure-every-root](../v1-measure-every-root/README.md): Measure every root (`O(n²)` time, `O(n)` space)
