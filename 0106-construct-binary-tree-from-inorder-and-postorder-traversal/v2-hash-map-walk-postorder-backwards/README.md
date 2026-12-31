# 106. Construct Binary Tree from Inorder and Postorder Traversal — v2: Hash map, walk postorder backwards

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/construct-binary-tree-from-inorder-and-postorder-traversal/)

## Problem

Given the `inorder` and `postorder` traversals of a binary tree with **unique** values, build and return the tree.

**Example 1**
```
Input:  inorder = [9,3,15,20,7], postorder = [9,15,7,20,3]
Output: [3,9,20,null,null,15,7]
```

**Example 2**
```
Input:  inorder = [-1], postorder = [-1]
Output: [-1]
```

**Constraints**
* `1 <= n <= 3000`; values are unique.

## Approach: Hash map, walk postorder backwards

> Postorder's last value is the root; build the right subtree first while walking postorder backwards.

**Mirror of the preorder version.** Read postorder from the end: each value is the root of the current inorder range. Split at its
inorder index (from a `HashMap`), and build the **right** subtree before the left, because postorder read backwards visits
root, right, left.

* Time: **O(n)** — one map lookup per node.
* Space: **O(n)** — the map and the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/build_tree_in_post.h` | Interface, with who frees what |
| `src/build_tree_in_post.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_build_tree_in_post.c` | Tests |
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

* [v1-cut-the-arrays](../v1-cut-the-arrays/README.md): Cut the arrays (`O(n²)` time, `O(n²)` space)
