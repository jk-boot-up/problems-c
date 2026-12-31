# 145. Binary Tree Postorder Traversal — v2: Reversed modified preorder

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-postorder-traversal/)

## Problem

Return the **postorder** traversal (left, right, node) of a binary tree's values.

**Example**
```
[1,null,2,3] → [3,2,1]
```

**Constraints**
* `0 <= n <= 100`

## Approach: Reversed modified preorder

> Postorder (left, right, node) is the reverse of a node, right, left traversal, which is easy with a stack.

**Reverse trick.** Traverse node, right, left with a stack (push the left child before the right), adding each value to the **front**
of the output list. The result is left, right, node.

* Time: **O(n)** — each node once.
* Space: **O(h)** — the stack (plus the output).

## Project layout

| Path | Contents |
|------|----------|
| `src/postorder_traversal.h` | Interface, with who frees what |
| `src/postorder_traversal.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_postorder_traversal.c` | Tests |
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

* [v1-recursion](../v1-recursion/README.md): Recursion (`O(n)` time, `O(h)` space)
* [v3-remember-the-last-written-node](../v3-remember-the-last-written-node/README.md): Remember the last written node (`O(n)` time, `O(h)` space)
