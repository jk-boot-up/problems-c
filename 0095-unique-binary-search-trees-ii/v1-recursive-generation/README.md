# 95. Unique Binary Search Trees II — v1: Recursive generation

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/unique-binary-search-trees-ii/)

## Problem

Return all structurally unique BSTs that store exactly the values `1..n`, in any order.

**Example**
```
n = 3 → 5 trees: [1,null,2,null,3], [1,null,3,2], [2,1,3], [3,1,null,null,2], [3,2,null,1]
```

**Constraints**
* `1 <= n <= 8`

## Approach: Recursive generation

> For each root r, combine every left tree built from smaller values with every right tree built from larger ones.

**Divide by the root.** `build(lo, hi)` returns all BSTs of `lo..hi`: for each root `r`, pair every tree of `build(lo, r-1)` with every tree of
`build(r+1, hi)` (each result gets its own copy of the subtrees, so that every tree can be freed on its own).

* Time: **O(n · Cₙ)** — Cₙ (the n-th Catalan number) trees, each assembled with O(n) work.
* Space: **O(n · Cₙ)** — the trees produced.

## Project layout

| Path | Contents |
|------|----------|
| `src/unique_bs_ts_ii.h` | Interface, with who frees what |
| `src/unique_bs_ts_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_unique_bs_ts_ii.c` | Tests |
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

* [v2-insert-the-largest-number](../v2-insert-the-largest-number/README.md): Insert the largest number (`O(n · Cₙ)` time, `O(n · Cₙ)` space)
