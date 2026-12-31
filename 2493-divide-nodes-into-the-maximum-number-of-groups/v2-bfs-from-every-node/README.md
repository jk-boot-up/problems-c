# 2493. Divide Nodes Into the Maximum Number of Groups — v2: BFS from every node

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/divide-nodes-into-the-maximum-number-of-groups/)

## Problem

Divide the nodes `1 … n` into groups numbered from 1 so that every edge connects two groups with neighbouring numbers. Return the largest possible number of groups, or -1.

**Example**
```
n = 6, edges = [[1,2],[1,4],[1,5],[2,6],[2,3],[4,6]] → 4
n = 3, edges = [[1,2],[2,3],[3,1]]                   → -1
```

**Constraints**
* `1 <= n <= 500`, up to `10^4` edges; the graph need not be connected

## Approach: BFS from every node

> The BFS levels from a start node are valid groups; the best start gives the longest chain.

**Levels.** In a BFS, an edge connects either neighbouring levels or two nodes of the same level. The second case means a cycle of odd length, so no division exists. Otherwise each start gives as many groups as levels, and more are impossible for that first node. Take the best start for every component and add the components. A component is identified by the smallest node reached.

* Time: **O(n · (n + e))** — one search per node.
* Space: **O(n + e)** — adjacency lists.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_groups.h` | Interface, with who frees what |
| `src/maximum_groups.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_maximum_groups.c` | Tests |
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

* [v1-all-distances-with-floyd-warshall](../v1-all-distances-with-floyd-warshall/README.md): All distances with Floyd-Warshall (`O(n³)` time, `O(n²)` space)
