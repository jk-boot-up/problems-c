# 147. Insertion Sort List — v2: Splice into a sorted list

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/insertion-sort-list/)

## Problem

Sort a linked list using insertion sort and return its head.

**Example**
```
4 → 2 → 1 → 3 becomes 1 → 2 → 3 → 4,   -1 → 5 → 3 → 4 → 0 becomes -1 → 0 → 3 → 4 → 5
```

**Constraints**
* `1 <= n <= 5000`

## Approach: Splice into a sorted list

> Take nodes one by one and splice each into its place in a growing sorted list.

**Dummy-headed sorted list.** For each node, walk from the dummy to find the last node smaller than it and splice it in. (A small speed-up:
restart the walk only when the new value is smaller than the previous insertion point.)

* Time: **O(n²)** — each insertion may walk the whole sorted part.
* Space: **O(1)** — nodes are re-linked.

## Project layout

| Path | Contents |
|------|----------|
| `src/insertion_sort_list.h` | Interface, with who frees what |
| `src/insertion_sort_list.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_insertion_sort_list.c` | Tests |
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

* [v1-sort-the-values-in-an-array](../v1-sort-the-values-in-an-array/README.md): Sort the values in an array (`O(n²)` time, `O(n)` space)
