# 105. Construct Binary Tree from Preorder and Inorder Traversal — v2: Hash map of inorder positions

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/construct-binary-tree-from-preorder-and-inorder-traversal/)

## Problem

Given the `preorder` and `inorder` traversals of a binary tree with **unique** values, build and return the tree.

**Example 1**
```
Input:  preorder = [3,9,20,15,7], inorder = [9,3,15,20,7]
Output: [3,9,20,null,null,15,7]
```

**Example 2**
```
Input:  preorder = [-1], inorder = [-1]
Output: [-1]
```

**Constraints**
* `1 <= n <= 3000`; values are unique.

## Approach: Hash map of inorder positions

> Preorder's first value is the root; its position in inorder splits the left and right subtrees.

**Divide by the root.** The next unused preorder value is the root of the current inorder range `[lo, hi]`. Its inorder index `m`
splits the range: `[lo, m-1]` is the left subtree, `[m+1, hi]` the right. Build left first, because preorder lists the left subtree
before the right. A `HashMap` from value to inorder index makes each split O(1).

* Time: **O(n)** — one map lookup per node.
* Space: **O(n)** — the map and the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/build_tree_pre_in.h` | Interface, with who frees what |
| `src/build_tree_pre_in.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_build_tree_pre_in.c` | Tests |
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

* [v1-linear-search-for-the-root](../v1-linear-search-for-the-root/README.md): Linear search for the root (`O(n²)` time, `O(h)` space)
