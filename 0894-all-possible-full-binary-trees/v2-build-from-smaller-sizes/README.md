# 894. All Possible Full Binary Trees — v2: Build from smaller sizes

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/all-possible-full-binary-trees/)

## Problem

In a full binary tree, every node has 0 or 2 children. Return all full binary trees with `n` nodes; all values are 0.

**Example**
```
n = 7 → 5 trees
n = 3 → [[0,0,0]]
```

**Constraints**
* `1 <= n <= 20`

## Approach: Build from smaller sizes

> A full tree is a root with two smaller full trees; compute all sizes in rising order.

**Combine subtrees.** One node is the root, the other `n - 1` are split into an odd number on the left and an odd number on the right. For even `n`, there is no tree. Lists of smaller sizes are computed once, and every tree gets its own copies of the subtrees, so that it can be freed on its own.

* Time: **O(2^n)** — the number of trees is a Catalan number, less than 2^n / n, and each has `n` nodes to copy.
* Space: **O(2^n)** — all trees with their nodes.

## Project layout

| Path | Contents |
|------|----------|
| `src/full_binary_trees.h` | Interface, with who frees what |
| `src/full_binary_trees.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_full_binary_trees.c` | Tests |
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

* [v1-plain-recursion](../v1-plain-recursion/README.md): Plain recursion (`O(3^(n/2) + trees)` time, `O(2^n)` space)
