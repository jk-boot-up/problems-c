# 104. Maximum Depth of Binary Tree — v2: Recursive DFS

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-depth-of-binary-tree/)

## Problem

Return the **maximum depth** of a binary tree: the number of nodes on the longest path from the root down to a leaf.

**Example 1**
```
Input:  root = [3,9,20,null,null,15,7]
Output: 3
```

**Example 2**
```
Input:  root = [1,null,2]
Output: 2
```

**Constraints**
* `0 <= n <= 10^4`; `-100 <= Node.val <= 100`

## Approach: Recursive DFS

> The depth of a tree is one more than the deeper of its two subtrees.

**Recursion.** `depth(NULL) = 0`; otherwise `1 + max(depth(left), depth(right))`.

* Time: **O(n)** — each node is visited once.
* Space: **O(h)** — the recursion stack, where h is the tree height (O(n) when skewed).

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_depth.h` | Interface, with who frees what |
| `src/maximum_depth.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_depth.c` | Tests |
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

* [v1-level-order-bfs](../v1-level-order-bfs/README.md): Level-order BFS (`O(n)` time, `O(n)` space)
