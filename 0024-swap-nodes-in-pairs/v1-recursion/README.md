# 24. Swap Nodes in Pairs — v1: Recursion

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/swap-nodes-in-pairs/)

## Problem

Swap every two adjacent nodes of a linked list and return its head. Change the links, not the values.

**Example**
```
1 → 2 → 3 → 4 becomes 2 → 1 → 4 → 3,   1 stays 1,   (empty) stays empty
```

**Constraints**
* `0 <= n <= 100`

## Approach: Recursion

> Swap the first two nodes and let a call handle the rest.

**Pair plus solved rest.** The second node becomes the new head and points to the first. The first one points to the result for everything behind the pair. With fewer than two nodes, nothing changes.

* Time: **O(n)** — one call per pair.
* Space: **O(n)** — recursion depth `n / 2`.

## Project layout

| Path | Contents |
|------|----------|
| `src/swap_nodes_in_pairs.h` | Interface, with who frees what |
| `src/swap_nodes_in_pairs.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_swap_nodes_in_pairs.c` | Tests |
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

* [v2-iterative-re-linking](../v2-iterative-re-linking/README.md): Iterative re-linking (`O(n)` time, `O(1)` space)
