# 2074. Reverse Nodes in Even Length Groups — v1: Swap values in an array

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reverse-nodes-in-even-length-groups/)

## Problem

The nodes are divided into groups of 1, 2, 3, … nodes; the last group may be incomplete. Reverse every group whose real length is even and return the head.

**Example**
```
[5,2,6,3,9,1,7,3,8,4] → [5,6,2,3,9,1,4,8,3,7]
[1,1,0,6]             → [1,0,1,6]
[1,1,0,6,5]           → [1,0,1,5,6]
```

**Constraints**
* up to `10^5` nodes

## Approach: Swap values in an array

> Copy the values, reverse the even groups there, and write them back.

**Array first.** Indices make the group borders easy to compute. The nodes stay where they are; only their values change.

* Time: **O(n)** — copying, reversing and writing back.
* Space: **O(n)** — the array.

## Project layout

| Path | Contents |
|------|----------|
| `src/reverse_even_length_groups.h` | Interface, with who frees what |
| `src/reverse_even_length_groups.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_reverse_even_length_groups.c` | Tests |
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

* [v2-count-each-group-then-reverse-it](../v2-count-each-group-then-reverse-it/README.md): Count each group, then reverse it (`O(n)` time, `O(1)` space)
