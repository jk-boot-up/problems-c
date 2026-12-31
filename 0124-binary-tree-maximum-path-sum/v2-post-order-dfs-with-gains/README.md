# 124. Binary Tree Maximum Path Sum — v2: Post-order DFS with gains

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-maximum-path-sum/)

## Problem

A **path** is a sequence of nodes connected by edges, each node used at most once; it need not pass through the root. Return the
maximum sum of node values over all non-empty paths.

**Example 1**
```
Input:  [1,2,3]
Output: 6   (2 → 1 → 3)
```

**Example 2**
```
Input:  [-10,9,20,null,null,15,7]
Output: 42   (15 → 20 → 7)
```

**Constraints**
* `1 <= n <= 3 * 10^4`; `-1000 <= Node.val <= 1000`

## Approach: Post-order DFS with gains

> Each node reports its best downward branch; the best path through it is the node plus both non-negative branches.

**Gain per node.** `gain(n)` = the best sum of a path that starts at `n` and goes down one side: `n.val + max(0, gain(left), gain(right))`.
While computing it, the best path that **bends** at `n` is `n.val + max(0, gain(left)) + max(0, gain(right))`; keep the maximum
over all nodes. Negative branches are dropped (max with 0).

* Time: **O(n)** — each node is visited once.
* Space: **O(h)** — the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_path_sum.h` | Interface, with who frees what |
| `src/maximum_path_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_path_sum.c` | Tests |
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

* [v1-test-every-node-as-the-top](../v1-test-every-node-as-the-top/README.md): Test every node as the top (`O(n · h)` time, `O(h)` space)
