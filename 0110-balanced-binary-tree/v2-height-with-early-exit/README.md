# 110. Balanced Binary Tree — v2: Height with early exit

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/balanced-binary-tree/)

## Problem

Return `true` if a binary tree is **height-balanced**: for every node, the heights of its two subtrees differ by at most 1.

**Example**
```
[3,9,20,null,null,15,7]     → true
[1,2,2,3,3,null,null,4,4]   → false
```

**Constraints**
* `0 <= n <= 5000`

## Approach: Height with early exit

> Compute heights bottom-up and return −1 as soon as any node's subtrees differ by more than one.

**Post-order heights.** `height(n)` returns -1 if the subtree is unbalanced, otherwise its height. Each node checks both child heights
once, so the whole tree is checked in one pass.

* Time: **O(n)** — each node once.
* Space: **O(h)** — the recursion stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/balanced_binary_tree.h` | Interface, with who frees what |
| `src/balanced_binary_tree.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_balanced_binary_tree.c` | Tests |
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

* [v1-measure-heights-at-each-node](../v1-measure-heights-at-each-node/README.md): Measure heights at each node (`O(n log n)` time, `O(h)` space)
