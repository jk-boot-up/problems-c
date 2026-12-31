# 802. Find Eventual Safe States — v1: Peel from the end

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-eventual-safe-states/)

## Problem

A node of a directed graph is safe if every path from it ends at a node without outgoing edges. Return all safe nodes in increasing order.

**Example**
```
[[1,2],[2,3],[5],[0],[5],[],[]]  → [2,4,5,6]
[[1,2,3,4],[1,2],[3,4],[0,4],[]] → [4]
```

**Constraints**
* `1 <= n <= 10^4`, up to `4 * 10^4` edges

## Approach: Peel from the end

> Start at the nodes without outgoing edges and go backwards.

**Reverse topological order.** A node is safe once all its outgoing edges lead to safe nodes. Count the open edges and reverse the graph. Each safe node lowers the count of its predecessors; at 0 they are safe too.

* Time: **O(n + e)** — each node and edge once.
* Space: **O(n + e)** — the reversed graph.

## Project layout

| Path | Contents |
|------|----------|
| `src/eventual_safe_states.h` | Interface, with who frees what |
| `src/eventual_safe_states.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_eventual_safe_states.c` | Tests |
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

* [v2-dfs-with-three-colours](../v2-dfs-with-three-colours/README.md): DFS with three colours (`O(n + e)` time, `O(n)` space)
