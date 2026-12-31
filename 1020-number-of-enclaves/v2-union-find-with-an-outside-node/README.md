# 1020. Number of Enclaves — v2: Union-find with an outside node

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-enclaves/)

## Problem

In a grid of `0` (sea) and `1` (land), a move goes to a 4-adjacent land cell or off the grid edge. Return the number of land cells from
which you **cannot** walk off the grid.

**Example**
```
0 0 0 0
1 0 1 0
0 1 1 0      → 3
0 0 0 0
```

**Constraints**
* `1 <= m, n <= 500`

## Approach: Union-find with an outside node

> Connect land cells with their neighbours and border cells with the outside.

**Groups instead of a search.** One extra node stands for everything beyond the border. After all connections, count the land cells that are not in the group of the outside.

* Time: **O(m · n)** — a constant number of connections per cell, each almost constant.
* Space: **O(m · n)** — the parents.

## Project layout

| Path | Contents |
|------|----------|
| `src/number_of_enclaves.h` | Interface, with who frees what |
| `src/number_of_enclaves.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_number_of_enclaves.c` | Tests |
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

* [v1-flood-fill-from-the-border](../v1-flood-fill-from-the-border/README.md): Flood fill from the border (`O(mn)` time, `O(mn)` space)
