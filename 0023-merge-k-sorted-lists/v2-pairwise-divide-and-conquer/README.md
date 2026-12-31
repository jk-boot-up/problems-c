# 23. Merge k Sorted Lists — v2: Pairwise divide and conquer

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Divide & Conquer &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/merge-k-sorted-lists/)

## Problem

You are given an array of `k` linked lists, each sorted ascending. Merge them into one sorted linked list and return its head.

**Example**
```
Input:  [[1,4,5],[1,3,4],[2,6]]
Output: 1 → 1 → 2 → 3 → 4 → 4 → 5 → 6
```

**Constraints**
* `0 <= k <= 10^4`; total nodes `N <= 10^4`

## Approach: Pairwise divide and conquer

> Merge the lists in pairs, round after round, like the upper levels of merge sort.

**Merge in rounds.** In each round merge list `i` with list `i + step` for `step = 1, 2, 4, …`. Each round halves the number of lists,
and every node takes part in one merge per round.

* Time: **O(N log k)** — log k rounds, each touching all N nodes.
* Space: **O(1)** — nodes are re-linked in place.

## Project layout

| Path | Contents |
|------|----------|
| `src/merge_k_sorted_lists.h` | Interface, with who frees what |
| `src/merge_k_sorted_lists.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_merge_k_sorted_lists.c` | Tests |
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

* [v1-min-heap-of-list-heads](../v1-min-heap-of-list-heads/README.md): Min-heap of list heads (`O(N log k)` time, `O(k)` space)
