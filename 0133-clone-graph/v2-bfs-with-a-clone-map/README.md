# 133. Clone Graph — v2: BFS with a clone map

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/clone-graph/)

## Problem

Given a reference to a node in a connected undirected graph, return a **deep copy** of the graph. Each node has an integer `val`
(1..n, unique) and a list of `neighbors`.

**Example**
```
Input:  adjList = [[2,4],[1,3],[2,4],[1,3]]   (a square 1-2-3-4)
Output: an identical but separate graph
```

**Constraints**
* `0 <= n <= 100`; no repeated edges or self-loops; the graph is connected.

## Approach: BFS with a clone map

> Map every original node to its copy the first time you see it; the map also stops cycles from looping forever.

**BFS + `HashMap`.** Copy the start node and enqueue it. For each dequeued node, look at its neighbours: create a copy
the first time a neighbour is seen (and enqueue it), then add the neighbour's copy to the current copy's neighbour list.

* Time: **O(V + E)** — each node and edge is processed once.
* Space: **O(V)** — the map and the queue.

## Project layout

| Path | Contents |
|------|----------|
| `src/clone_graph.h` | Interface, with who frees what |
| `src/clone_graph.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_clone_graph.c` | Tests |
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

* [v1-recursive-dfs-with-a-clone-map](../v1-recursive-dfs-with-a-clone-map/README.md): Recursive DFS with a clone map (`O(V + E)` time, `O(V)` space)
