# 530. Minimum Absolute Difference in BST — v1: Compare all pairs

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-absolute-difference-in-bst/)

## Problem

Given the root of a **BST**, return the minimum absolute difference between the values of any two different nodes.

**Example 1**
```
Input:  [4,2,6,1,3]
Output: 1
```

**Example 2**
```
Input:  [1,0,48,null,null,12,49]
Output: 1
```

**Constraints**
* `2 <= n <= 10^4`; `0 <= Node.val <= 10^5`

## Approach: Compare all pairs

> Collect the values and test every difference.

**Brute force.** This works for any tree, since the order of a search tree is not used.

* Time: **O(n²)** — all pairs.
* Space: **O(n)** — the values.

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_difference_bst.h` | Interface, with who frees what |
| `src/minimum_difference_bst.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_minimum_difference_bst.c` | Tests |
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

* [v2-in-order-with-previous-value](../v2-in-order-with-previous-value/README.md): In-order with previous value (`O(n)` time, `O(h)` space)
