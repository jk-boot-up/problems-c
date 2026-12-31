# 513. Find Bottom Left Tree Value — v1: Right-to-left BFS

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-bottom-left-tree-value/)

## Problem

Return the leftmost value in the **last** row of a binary tree.

**Example**
```
[2,1,3]                          → 1
[1,2,3,4,null,5,6,null,null,7]   → 7
```

**Constraints**
* `1 <= n <= 10^4`

## Approach: Right-to-left BFS

> Do a BFS that visits each level right to left; the very last node dequeued is the bottom-left one.

**Reverse BFS.** Enqueue the right child before the left child. Then the last node dequeued is in the deepest level and is its leftmost
node.

* Time: **O(n)** — every node enters the queue once.
* Space: **O(n)** — the queue array has room for all nodes; only the widest level waits at the same time.

## Project layout

| Path | Contents |
|------|----------|
| `src/bottom_left_value.h` | Interface, with who frees what |
| `src/bottom_left_value.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_bottom_left_value.c` | Tests |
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

* [v2-depth-first-search](../v2-depth-first-search/README.md): Depth-first search (`O(n)` time, `O(h)` space)
