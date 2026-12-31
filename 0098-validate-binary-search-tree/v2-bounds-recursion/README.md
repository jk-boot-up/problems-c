# 98. Validate Binary Search Tree — v2: Bounds recursion

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/validate-binary-search-tree/)

## Problem

Return `true` if a binary tree is a valid **BST**: every node's left subtree holds only smaller values, its right subtree only larger
values, and both subtrees are BSTs.

**Example 1**
```
Input:  [2,1,3]
Output: true
```

**Example 2**
```
Input:  [5,1,4,null,null,3,6]
Output: false   (3 is in the right subtree of 5 but smaller than 5)
```

**Constraints**
* `1 <= n <= 10^4`; `-2^31 <= Node.val <= 2^31 - 1`

## Approach: Bounds recursion

> Every node must lie strictly inside the (low, high) window inherited from its ancestors.

**Pass down bounds.** `valid(n, low, high)` requires `low < n.val < high`; the left child gets `(low, n.val)` and the right child
`(n.val, high)`. Use `long long` bounds so values equal to `INT_MIN` / `INT_MAX` work.

* Time: **O(n)** — each node is checked once.
* Space: **O(h)** — the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/validate_bst.h` | Interface, with who frees what |
| `src/validate_bst.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_validate_bst.c` | Tests |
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

* [v1-in-order-must-increase](../v1-in-order-must-increase/README.md): In-order must increase (`O(n)` time, `O(h)` space)
