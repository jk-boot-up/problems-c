# 107. Binary Tree Level Order Traversal II — v2: Depth-first search

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-level-order-traversal-ii/)

## Problem

Return the level-order traversal from the **bottom** level up (each level left to right).

**Example**
```
[3,9,20,null,null,15,7] → [[15,7],[9,20],[3]]
```

**Constraints**
* `0 <= n <= 2000`

## Approach: Depth-first search

> Add each node to the list of its depth and reverse the levels at the end.

**Recursion.** Visiting the left child first keeps the order inside a level. The first node of a level creates its list.

* Time: **O(n)** — one visit per node.
* Space: **O(h)** — recursion depth, up to `n`, besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/level_order_bottom.h` | Interface, with who frees what |
| `src/level_order_bottom.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_level_order_bottom.c` | Tests |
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

* [v1-bfs-prepend-levels](../v1-bfs-prepend-levels/README.md): BFS, prepend levels (`O(n)` time, `O(n)` space)
