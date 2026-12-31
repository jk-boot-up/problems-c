# 1020. Number of Enclaves — v1: Flood fill from the border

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

## Approach: Flood fill from the border

> Sink every land cell reachable from the border; whatever land is left cannot walk off the grid.

**Reverse the question.** A land cell can escape iff it is connected to a border land cell. Flood fill (iteratively, with a stack) from
every border land cell, marking cells as visited. Count the land cells that were never reached.

* Time: **O(mn)** — each cell is sunk or counted at most once.
* Space: **O(mn)** — the visited marks and stack.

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

* [v2-union-find-with-an-outside-node](../v2-union-find-with-an-outside-node/README.md): Union-find with an outside node (`O(m · n)` time, `O(m · n)` space)
