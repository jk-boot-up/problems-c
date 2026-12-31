# 653. Two Sum IV - Input is a BST — v2: DFS with a seen set

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/two-sum-iv-input-is-a-bst/)

## Problem

Return `true` if two different nodes of the BST have values summing to `k`.

**Example**
```
root = [5,3,6,2,4,null,7], k = 9 → true,   k = 28 → false
```

**Constraints**
* `1 <= n <= 10^4`

## Approach: DFS with a seen set

> Traverse the tree, checking whether k − value has already been seen.

**Hash set.** Visit every node; if `k - val` is in the `HashMap`, return true; otherwise add `val`.

* Time: **O(n)** — each node once.
* Space: **O(n)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/two_sum_iv.h` | Interface, with who frees what |
| `src/two_sum_iv.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_two_sum_iv.c` | Tests |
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

* [v1-search-the-partner-in-the-tree](../v1-search-the-partner-in-the-tree/README.md): Search the partner in the tree (`O(n · h)` time, `O(h)` space)
