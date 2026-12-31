# 142. Linked List Cycle II — v1: Visited-node set

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/linked-list-cycle-ii/)

## Problem

Return the node where the cycle in a linked list begins, or `NULL` if there is no cycle. Do not modify the list.

**Example**
```
3 → 2 → 0 → -4 → (back to 2)   → the node with value 2
1 → 2 → (back to 1)            → the node with value 1
```

**Constraints**
* `0 <= n <= 10^4`

**Follow-up:** O(1) memory.

## Approach: Visited-node set

> The first node visited twice is the start of the cycle.

**`HashMap` of nodes.** Walk the list; the first node already in the set is where the cycle begins.

* Time: **O(n)** — each node once.
* Space: **O(n)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/linked_list_cycle_ii.h` | Interface, with who frees what |
| `src/linked_list_cycle_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_linked_list_cycle_ii.c` | Tests |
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

* [v2-floyd-meet-then-find-the-entrance](../v2-floyd-meet-then-find-the-entrance/README.md): Floyd: meet, then find the entrance (`O(n)` time, `O(1)` space)
