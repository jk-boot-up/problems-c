# 1008. Construct Binary Search Tree from Preorder Traversal — v3: Recursion with an upper bound

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/construct-binary-search-tree-from-preorder-traversal/)

## Problem

Build the binary search tree that has the given preorder traversal (root, left subtree, right subtree).

**Example**
```
[8,5,1,7,10,12] → [8,5,10,1,7,null,12]
[1,3]           → [1,null,3]
```

**Constraints**
* up to `100` different values

## Approach: Recursion with an upper bound

> Take values one after the other as long as they fit below the current bound.

**One shared index.** The next value becomes the root of the current subtree if it is smaller than the bound. Its left subtree may only take values smaller than itself, its right subtree values below the old bound. A value that is too large is left for an ancestor.

* Time: **O(n)** — each value becomes a node once.
* Space: **O(n)** — recursion depth for a chain.

## Project layout

| Path | Contents |
|------|----------|
| `src/bst_from_preorder.h` | Interface, with who frees what |
| `src/bst_from_preorder.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_bst_from_preorder.c` | Tests |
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

* [v1-insert-one-by-one](../v1-insert-one-by-one/README.md): Insert one by one (`O(n²)` time, `O(1)` space)
* [v2-stack-of-open-ancestors](../v2-stack-of-open-ancestors/README.md): Stack of open ancestors (`O(n)` time, `O(n)` space)
