# 103. Binary Tree Zigzag Level Order Traversal — v1: Normal levels, then reverse

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-tree-zigzag-level-order-traversal/)

## Problem

Return the zigzag level-order traversal: the first level left to right, the next right to left, and so on.

**Example**
```
Input:  [3,9,20,null,null,15,7]
Output: [[3],[20,9],[15,7]]
```

**Constraints**
* `0 <= n <= 2000`

## Approach: Normal levels, then reverse

> Collect the levels from left to right and turn every second one around.

**Two steps.** A depth-first search puts each value into the list of its depth. Since left children are visited first, all lists are in normal order. Finally, reverse the lists with an odd depth.

* Time: **O(n)** — each value is stored once and moved at most once.
* Space: **O(n)** — recursion depth up to the height; the lists are the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/zigzag_level_order.h` | Interface, with who frees what |
| `src/zigzag_level_order.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_zigzag_level_order.c` | Tests |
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

* [v2-bfs-with-alternating-direction](../v2-bfs-with-alternating-direction/README.md): BFS with alternating direction (`O(n)` time, `O(n)` space)
