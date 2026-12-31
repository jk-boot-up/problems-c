# 199. Binary Tree Right Side View — v1: Right-first DFS

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-right-side-view/)

## Problem

Imagine standing on the right side of a binary tree. Return the values you can see, from top to bottom.

**Example 1**
```
Input:  [1,2,3,null,5,null,4]
Output: [1,3,4]
```

**Example 2**
```
Input:  [1,2,3,4,null,null,null,5]
Output: [1,3,4,5]
```

**Constraints**
* `0 <= n <= 100`

## Approach: Right-first DFS

> Visit right children before left; the first node reached at each depth is visible.

**DFS, right child first.** When `depth == out.size()`, this is the first node seen at that depth, and right-first order makes
it the rightmost.

* Time: **O(n)** — each node is visited once.
* Space: **O(h)** — the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/right_side_view.h` | Interface, with who frees what |
| `src/right_side_view.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_right_side_view.c` | Tests |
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

* [v2-level-order-bfs](../v2-level-order-bfs/README.md): Level-order BFS (`O(n)` time, `O(n)` space)
