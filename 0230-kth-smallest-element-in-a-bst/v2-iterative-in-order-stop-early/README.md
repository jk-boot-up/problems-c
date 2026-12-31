# 230. Kth Smallest Element in a BST — v2: Iterative in-order, stop early

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/kth-smallest-element-in-a-bst/)

## Problem

Given the root of a BST and an integer `k`, return the `k`-th smallest value (1-indexed).

**Example 1**
```
Input:  root = [3,1,4,null,2], k = 1
Output: 1
```

**Example 2**
```
Input:  root = [5,3,6,2,4,null,null,1], k = 3
Output: 3
```

**Constraints**
* `1 <= k <= n <= 10^4`

## Approach: Iterative in-order, stop early

> Walk the BST in order and stop at the k-th visited node.

**Stack-based in-order.** Push the left spine; pop a node (the next smallest), decrement `k`; when `k` hits 0, return it. Otherwise
push the left spine of its right child.

* Time: **O(h + k)** — descend once, then pop k nodes.
* Space: **O(h)** — the stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/kth_smallest_bst.h` | Interface, with who frees what |
| `src/kth_smallest_bst.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_kth_smallest_bst.c` | Tests |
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

* [v1-full-in-order-list](../v1-full-in-order-list/README.md): Full in-order list (`O(n)` time, `O(n)` space)
