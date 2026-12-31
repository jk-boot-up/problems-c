# 203. Remove Linked List Elements — v1: Recursion

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/remove-linked-list-elements/)

## Problem

Remove all nodes with the value `val` from a linked list and return the new head.

**Example**
```
[1,2,6,3,4,5,6], val = 6 → [1,2,3,4,5]
[7,7,7,7], val = 7       → []
```

**Constraints**
* up to `10^4` nodes

## Approach: Recursion

> Clean the rest first, then decide about the head.

**One node per call.** The result for the list is the cleaned rest, with the head in front unless it has the value.

* Time: **O(n)** — one call per node.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/remove_list_elements.h` | Interface, with who frees what |
| `src/remove_list_elements.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_remove_list_elements.c` | Tests |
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

* [v2-dummy-node](../v2-dummy-node/README.md): Dummy node (`O(n)` time, `O(1)` space)
