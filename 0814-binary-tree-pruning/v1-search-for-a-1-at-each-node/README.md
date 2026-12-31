# 814. Binary Tree Pruning — v1: Search for a 1 at each node

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-pruning/)

## Problem

Remove every subtree that contains no 1 and return the root (or `NULL`).

**Example**
```
[1,null,0,0,1]      → [1,null,0,null,1]
[1,0,1,0,0,0,1]     → [1,null,1,null,1]
[1,1,0,1,1,0,1,0]   → [1,1,0,1,1,null,1]
```

**Constraints**
* up to `200` nodes with values 0 and 1

## Approach: Search for a 1 at each node

> Ask for every node from the top whether its subtree contains a 1.

**Top down.** If the subtree has no 1, cut it off at once; otherwise go on with the children. The lower nodes are searched again for each node above.

* Time: **O(n · h)** — O(n²) for a chain.
* Space: **O(h)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/prune_tree.h` | Interface, with who frees what |
| `src/prune_tree.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_prune_tree.c` | Tests |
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

* [v2-prune-from-below](../v2-prune-from-below/README.md): Prune from below (`O(n)` time, `O(h)` space)
