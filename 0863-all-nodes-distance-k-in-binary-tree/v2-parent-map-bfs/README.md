# 863. All Nodes Distance K in Binary Tree — v2: Parent map + BFS

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/all-nodes-distance-k-in-binary-tree/)

## Problem

Given the root of a binary tree, a `target` node in it and an integer `k`, return the values of all nodes exactly `k` edges away from
`target`, in any order.

**Example**
```
root = [3,5,1,6,2,0,8,null,null,7,4], target = 5, k = 2 → [7,4,1]
root = [1], target = 1, k = 3 → []
```

**Constraints**
* `1 <= n <= 500`, unique values, `0 <= k <= 1000`

## Approach: Parent map + BFS

> Record each node's parent, then the tree is an undirected graph; BFS k steps from the target.

**Make it a graph.** One DFS stores each node's parent in a `HashMap` (keyed by node identity). Now every node has up to three
neighbours: left, right and parent. Run BFS from `target` for `k` levels, with a visited set so no node is used twice; the last level is
the answer.

* Time: **O(n)** — one pass for the parents and one search, each visiting a node once.
* Space: **O(n)** — the parent map, visited set and queue.

## Project layout

| Path | Contents |
|------|----------|
| `src/distance_k.h` | Interface, with who frees what |
| `src/distance_k.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_distance_k.c` | Tests |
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

* [v1-recursion-with-distances](../v1-recursion-with-distances/README.md): Recursion with distances (`O(n)` time, `O(n)` space)
