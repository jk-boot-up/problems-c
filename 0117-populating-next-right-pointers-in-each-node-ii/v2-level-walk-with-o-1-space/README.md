# 117. Populating Next Right Pointers in Each Node II — v2: Level walk with O(1) space

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Tree General &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/populating-next-right-pointers-in-each-node-ii/)

## Problem

Each node of a binary tree has an extra pointer `next`. Set every `next` to the node immediately to its right on the same level, or
to `NULL` if there is none. The tree is not necessarily perfect.

**Example**
```
Input:  [1,2,3,4,5,null,7]
Output: levels linked as  1 → null,  2 → 3 → null,  4 → 5 → 7 → NULL
```

**Constraints**
* `0 <= n <= 6000`; `-100 <= Node.val <= 100`

**Follow-up:** constant extra space (the recursion stack does not count).

## Approach: Level walk with O(1) space

> Walk each level through the next pointers already set, and link the children into the level below.

**Use the current level as a linked list.** Starting from `levelStart`, walk the level through `next`. For each node, append its
children to a chain for the next level, using a `dummy` head and a `tail` pointer. When the level ends, move to `dummy.next`.

* Time: **O(n)** — each node is visited once.
* Space: **O(1)** — a dummy node and two pointers.

## Project layout

| Path | Contents |
|------|----------|
| `src/populating_next_right.h` | Interface, with who frees what |
| `src/populating_next_right.c` | Solution |
| `tests/test_populating_next_right.c` | Tests |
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

* [v1-bfs-with-a-queue](../v1-bfs-with-a-queue/README.md): BFS with a queue (`O(n)` time, `O(w)` space)
