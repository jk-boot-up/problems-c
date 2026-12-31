# 965. Univalued Binary Tree — v2: Compare with the parent

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Tree DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/univalued-binary-tree/)

## Problem

Return whether all nodes of a binary tree have the same value.

**Example**
```
[1,1,1,1,1,null,1] → true
[2,2,2,5,2]        → false
```

**Constraints**
* `1` to `100` nodes

## Approach: Compare with the parent

> If each child has the value of its parent, all values are equal.

**Recursion.** Pass the value of the root down. An empty subtree is fine; a node with another value ends the search.

* Time: **O(n)** — each node at most once.
* Space: **O(h)** — recursion depth; O(n) for a chain.

## Project layout

| Path | Contents |
|------|----------|
| `src/univalued_tree.h` | Interface, with who frees what |
| `src/univalued_tree.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_univalued_tree.c` | Tests |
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

* [v1-level-by-level](../v1-level-by-level/README.md): Level by level (`O(n)` time, `O(n)` space)
