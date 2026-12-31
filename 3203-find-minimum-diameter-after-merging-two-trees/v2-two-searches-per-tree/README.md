# 3203. Find Minimum Diameter After Merging Two Trees — v2: Two searches per tree

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-minimum-diameter-after-merging-two-trees/)

## Problem

Two trees are given by their edges. Connect one node of the first with one node of the second by a new edge. Return the smallest possible diameter (longest path, in edges) of the result.

**Example**
```
edges1 = [[0,1],[0,2],[0,3]], edges2 = [[0,1]] → 3
```

**Constraints**
* up to `10^5` nodes each

## Approach: Two searches per tree

> Connect the middle nodes of both trees; only the two diameters matter.

**Centers.** From the center of a tree with diameter `d`, every node is at most `⌈d / 2⌉` away. A path over the new edge therefore has at most `⌈d1 / 2⌉ + 1 + ⌈d2 / 2⌉` edges, and no connection is better. The old diameters remain, so take the maximum of the three. A diameter needs two searches: the farthest node from anywhere is one end of a longest path; the farthest from there is the other.

* Time: **O(n + m)** — two breadth-first searches per tree.
* Space: **O(n + m)** — adjacency lists.

## Project layout

| Path | Contents |
|------|----------|
| `src/merge_trees_diameter.h` | Interface, with who frees what |
| `src/merge_trees_diameter.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_merge_trees_diameter.c` | Tests |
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

* [v1-search-from-every-node](../v1-search-from-every-node/README.md): Search from every node (`O(n² + m²)` time, `O(n + m)` space)
