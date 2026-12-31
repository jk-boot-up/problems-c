# 2096. Step-By-Step Directions From a Binary Tree Node to Another — v2: Cut the common beginning

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/step-by-step-directions-from-a-binary-tree-node-to-another/)

## Problem

Return the shortest way from the node `startValue` to the node `destValue` as a string of `L` (left child), `R` (right child) and `U` (parent). All values are different.

**Example**
```
[5,1,2,3,null,6,4], 3 → 6 : "UURL"
[2,1], 2 → 1              : "L"
```

**Constraints**
* `2 <= n <= 10^5`

## Approach: Cut the common beginning

> Find the ways from the root to both nodes, drop their common part, and go up for the rest of the first.

**Paths from the root.** A search records the letters on the way down to each node. As long as both paths agree, they share the same ancestors; the first difference is right below the lowest common ancestor. Replace the rest of the start path by `U`s and append the rest of the other.

* Time: **O(n)** — two searches.
* Space: **O(n)** — paths and recursion.

## Project layout

| Path | Contents |
|------|----------|
| `src/tree_directions.h` | Interface, with who frees what |
| `src/tree_directions.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_tree_directions.c` | Tests |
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

* [v1-search-with-parent-links](../v1-search-with-parent-links/README.md): Search with parent links (`O(n)` time, `O(n)` space)
