# 100. Same Tree — v1: Queue of pairs

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/same-tree/)

## Problem

Given the roots `p` and `q` of two binary trees, return `true` if they are structurally identical with equal values in every node.

**Example 1**
```
Input:  p = [1,2,3], q = [1,2,3]
Output: true
```

**Example 2**
```
Input:  p = [1,2], q = [1,null,2]
Output: false
```

**Constraints**
* `0 <= n <= 100`; `-10^4 <= Node.val <= 10^4`

## Approach: Queue of pairs

> Compare the nodes level by level without recursion.

**Breadth-first search.** The queue holds pairs of places that must be equal. Two empty places are fine; one empty place or different values end the comparison. The children are added in the same order for both trees.

* Time: **O(n)** — each pair is compared once.
* Space: **O(n)** — the queue array has room for all pairs; only the widest level waits at the same time.

## Project layout

| Path | Contents |
|------|----------|
| `src/same_tree.h` | Interface, with who frees what |
| `src/same_tree.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_same_tree.c` | Tests |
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

* [v2-recursive-comparison](../v2-recursive-comparison/README.md): Recursive comparison (`O(n)` time, `O(h)` space)
