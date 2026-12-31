# 1443. Minimum Time to Collect All Apples in a Tree — v2: Climb up from each apple

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-time-to-collect-all-apples-in-a-tree/)

## Problem

A tree has the nodes `0 … n-1`; some hold an apple. Walking over an edge takes one second. Return the smallest time to collect all apples, beginning and ending at node 0.

**Example**
```
n = 7, [[0,1],[0,2],[1,4],[1,5],[2,3],[2,6]], apples at 2, 4, 5 → 8
the same tree with apples at 2, 5 → 6
no apples → 0
```

**Constraints**
* up to `10^5` nodes

## Approach: Climb up from each apple

> Each edge on the way from an apple to the root is used twice, but counted only once per direction.

**Mark the needed nodes.** A breadth-first search gives the parent of each node. From every apple, go up until a node is reached that is already marked. Each newly marked node stands for the edge to its parent, which costs 2 seconds. No recursion, so deep trees are no problem.

* Time: **O(n)** — every node is marked at most once.
* Space: **O(n)** — lists, parents and marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/collect_apples.h` | Interface, with who frees what |
| `src/collect_apples.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_collect_apples.c` | Tests |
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

* [v1-ask-every-subtree](../v1-ask-every-subtree/README.md): Ask every subtree (`O(n)` time, `O(n)` space)
