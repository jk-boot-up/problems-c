# 173. Binary Search Tree Iterator — v2: Controlled stack

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-search-tree-iterator/)

## Problem

Implement an iterator over a BST that returns values in **ascending** (in-order) order:
* `BSTIterator(TreeNode root)`
* `int next()`: the next smallest value (always valid when called)
* `bool hasNext()`

**Example**
```
root = [7,3,15,null,null,9,20]
next() → 3, next() → 7, hasNext() → true, next() → 9, next() → 15, next() → 20, hasNext() → false
```

**Constraints**
* `1 <= n <= 10^5`

**Follow-up:** O(1) average time per call and O(h) memory.

## Approach: Controlled stack

> Keep a stack of the leftmost path; next() pops a node and pushes the leftmost path of its right child.

**Stack of pending ancestors.** Push the whole left spine from the root. `next()` pops the top (the smallest unvisited value), then
pushes the left spine of its right child.

* Time: **O(1)** — amortized per call: each node is pushed and popped once over the whole iteration.
* Space: **O(h)** — the stack holds at most one root-to-leaf path.

## Project layout

| Path | Contents |
|------|----------|
| `src/bst_iterator.h` | Interface, with who frees what |
| `src/bst_iterator.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_bst_iterator.c` | Tests |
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

* [v1-flatten-to-a-list-first](../v1-flatten-to-a-list-first/README.md): Flatten to a list first (`O(1)` time, `O(n)` space)
