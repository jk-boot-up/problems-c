# 3217. Delete Nodes From Linked List Present in Array — v2: Set and dummy node

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Linked List &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/delete-nodes-from-linked-list-present-in-array/)

## Problem

Remove all nodes whose value occurs in `nums` from the linked list and return its head. At least one node remains.

**Example**
```
nums = [1,2,3], [1,2,3,4,5] → [4,5]
nums = [1], [1,2,1,2,1,2]   → [2,2,2]
```

**Constraints**
* up to `10^5` numbers and nodes

## Approach: Set and dummy node

> A set answers whether a value must go; a dummy node makes the head a normal case.

**Look ahead.** `node` is always the last node that stays. If the value behind it is in the set, skip that node by changing the link; otherwise, move on.

* Time: **O(n + m)** — `m` numbers for the set, `n` nodes.
* Space: **O(m)** — the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/delete_nodes_in_array.h` | Interface, with who frees what |
| `src/delete_nodes_in_array.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/list_node.h` | Linked list node and helpers |
| `tests/test_delete_nodes_in_array.c` | Tests |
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

* [v1-search-in-the-array](../v1-search-in-the-array/README.md): Search in the array (`O(n · m)` time, `O(1)` space)
