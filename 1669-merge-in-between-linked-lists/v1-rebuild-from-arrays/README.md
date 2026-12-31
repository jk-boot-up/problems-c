# 1669. Merge In Between Linked Lists — v1: Rebuild from arrays

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/merge-in-between-linked-lists/)

## Problem

Remove the nodes from position `a` to `b` (0-based) of `list1` and put `list2` in their place.

**Example**
```
[10,1,13,6,9,5], a = 3, b = 4, [1000000,1000001,1000002] → [10,1,13,1000000,1000001,1000002,5]
```

**Constraints**
* `1 <= a <= b < list1.length - 1`

## Approach: Rebuild from arrays

> Copy both lists into one array and build a new list.

**Collect the values.** Take the first `a` values of `list1`, all of `list2`, then the rest of `list1`. This needs extra memory and creates new nodes.

* Time: **O(n + m)** — every value once.
* Space: **O(n + m)** — the collected values.

## Project layout

| Path | Contents |
|------|----------|
| `src/merge_in_between.h` | Interface, with who frees what |
| `src/merge_in_between.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_merge_in_between.c` | Tests |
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

* [v2-relink-two-borders](../v2-relink-two-borders/README.md): Relink two borders (`O(n + m)` time, `O(1)` space)
