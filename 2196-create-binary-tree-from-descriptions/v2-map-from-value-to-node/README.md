# 2196. Create Binary Tree From Descriptions — v2: Map from value to node

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/create-binary-tree-from-descriptions/)

## Problem

Each `descriptions[i] = [parent, child, isLeft]` says that `child` is the left (1) or right (0) child of `parent`. All values are unique. Build the binary tree and return its root.

**Example**
```
[[20,15,1],[20,17,0],[50,20,1],[50,80,0],[80,19,1]] → [50,20,80,15,17,19]
[[1,2,1],[2,3,0],[3,4,1]]                           → [1,2,null,null,3,4]
```

**Constraints**
* up to `10^4` descriptions

## Approach: Map from value to node

> Create every node once, link parents with children, and the root is the only node that is nobody's child.

**Nodes on demand.** Look up both values in a map and create missing nodes. Link them, and put the child in a set. The root never appears as a child.

* Time: **O(n)** — constant work per description.
* Space: **O(n)** — map and set.

## Project layout

| Path | Contents |
|------|----------|
| `src/tree_from_descriptions.h` | Interface, with who frees what |
| `src/tree_from_descriptions.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_tree_from_descriptions.c` | Tests |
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

* [v1-find-the-root-then-search-the-children](../v1-find-the-root-then-search-the-children/README.md): Find the root, then search the children (`O(n²)` time, `O(n)` space)
