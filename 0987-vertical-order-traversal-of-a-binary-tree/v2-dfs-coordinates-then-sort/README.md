# 987. Vertical Order Traversal of a Binary Tree — v2: DFS coordinates, then sort

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Binary Tree DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/vertical-order-traversal-of-a-binary-tree/)

## Problem

The root is at `(row 0, col 0)`; children are at `(row + 1, col - 1)` and `(row + 1, col + 1)`. Return the values column by column from left to right, each column from top
to bottom; nodes in the same place are ordered by value.

**Example**
```
[3,9,20,null,null,15,7] → [[9],[3,15],[20],[7]]
[1,2,3,4,5,6,7]         → [[4],[2],[1,5,6],[3],[7]]
```

**Constraints**
* `1 <= number of nodes <= 1000`

## Approach: DFS coordinates, then sort

> Give every node a column, row and value, sort by those three, and cut the list where the column changes.

**Sort by position.** A depth-first walk records `(col, row, val)` for every node. Sorting by these three keys gives exactly the requested order; start a new list whenever the
column changes.

* Time: **O(n log n)** — sorting all nodes.
* Space: **O(n)** — the records.

## Project layout

| Path | Contents |
|------|----------|
| `src/vertical_traversal.h` | Interface, with who frees what |
| `src/vertical_traversal.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_vertical_traversal.c` | Tests |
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

* [v1-one-heap-per-column](../v1-one-heap-per-column/README.md): One heap per column (`O(n log n)` time, `O(n)` space)
