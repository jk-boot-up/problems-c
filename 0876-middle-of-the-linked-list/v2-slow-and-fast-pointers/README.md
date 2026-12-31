# 876. Middle of the Linked List — v2: Slow and fast pointers

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/middle-of-the-linked-list/)

## Problem

Return the middle node of a linked list; with two middle nodes, return the second.

**Example**
```
1→2→3→4→5 → node 3,   1→2→3→4→5→6 → node 4
```

**Constraints**
* `1 <= n <= 100`

## Approach: Slow and fast pointers

> Fast moves two steps for each step of slow; when fast reaches the end, slow is in the middle.

**Tortoise and hare.** Move slow by 1 and fast by 2 while fast and fast.next exist.

* Time: **O(n)** — one pass.
* Space: **O(1)** — two pointers.

## Project layout

| Path | Contents |
|------|----------|
| `src/middle_of_linked_list.h` | Interface, with who frees what |
| `src/middle_of_linked_list.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_middle_of_linked_list.c` | Tests |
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

* [v1-count-first](../v1-count-first/README.md): Count first (`O(n)` time, `O(1)` space)
