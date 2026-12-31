# 437. Path Sum III — v2: Prefix sums on the path

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/path-sum-iii/)

## Problem

Count the downward paths (from a node to one of its descendants, not necessarily root or leaf) whose values sum to `targetSum`.

**Example**
```
root = [10,5,-3,3,2,null,11,3,-2,null,1], targetSum = 8 → 3
```

**Constraints**
* `0 <= n <= 1000`; sums may need 64 bits.

## Approach: Prefix sums on the path

> Prefix sums along the root-to-node path: a downward path ending here sums to target when an earlier prefix equals current − target.

**Prefix-sum counts.** Keep a `HashMap` of prefix sums on the current root-to-node path. At each node, add the count of
`prefix - target`, insert the new prefix, recurse, then remove it when backtracking.

* Time: **O(n)** — O(1) map work per node.
* Space: **O(h)** — the map holds one entry per path node, plus the recursion.

## Project layout

| Path | Contents |
|------|----------|
| `src/path_sum_iii.h` | Interface, with who frees what |
| `src/path_sum_iii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/tree_node.h` | Binary tree node and helpers |
| `tests/test_path_sum_iii.c` | Tests |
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

* [v1-start-at-every-node](../v1-start-at-every-node/README.md): Start at every node (`O(n · h)` time, `O(h)` space)
