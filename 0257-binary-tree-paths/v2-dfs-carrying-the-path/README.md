# 257. Binary Tree Paths — v2: DFS carrying the path

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Tree DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-paths/)

## Problem

Return all root-to-leaf paths of a binary tree, in any order, written as `"a->b->c"`.

**Example**
```
[1,2,3,null,5] → ["1->2->5","1->3"]
[1]            → ["1"]
```

**Constraints**
* `1 <= n <= 100`

## Approach: DFS carrying the path

> Carry the path string down; at a leaf, the path is complete.

**DFS.** Pass the path so far into each call. Append the current value; at a leaf, record the path; otherwise recurse into the children
with `"->"` appended. A string buffer that is trimmed back after each call avoids copying.

* Time: **O(n · h)** — each leaf's path has up to `h` values to write.
* Space: **O(h)** — the recursion and the buffer.

## Project layout

| Path | Contents |
|------|----------|
| `src/binary_tree_paths.h` | Interface, with who frees what |
| `src/binary_tree_paths.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_binary_tree_paths.c` | Tests |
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

* [v1-stack-with-texts](../v1-stack-with-texts/README.md): Stack with texts (`O(n · h)` time, `O(n · h)` space)
