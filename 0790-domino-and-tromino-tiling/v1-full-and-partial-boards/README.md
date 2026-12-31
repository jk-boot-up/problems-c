# 790. Domino and Tromino Tiling — v1: Full and partial boards

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/domino-and-tromino-tiling/)

## Problem

Count the ways to tile a `2 × n` board with `2 × 1` dominoes and L-shaped trominoes (both may be rotated). Return the count modulo
`10^9 + 7`.

**Example**
```
n = 3 → 5,   n = 1 → 1
```

**Constraints**
* `1 <= n <= 1000`

## Approach: Full and partial boards

> Count complete boards and boards with one cell sticking out.

**Two states.** `full[i]` counts tilings of exactly `i` columns, `part[i]` those of `i` columns plus one more cell in the next column (for one fixed side). A full board ends with a vertical domino, two horizontal ones, or a tromino that closes a partial board on either side. A partial board ends with a tromino on a full one or a horizontal domino on a partial one.

* Time: **O(n)** — two sums per column.
* Space: **O(n)** — two tables.

## Project layout

| Path | Contents |
|------|----------|
| `src/domino_tromino_tiling.h` | Interface, with who frees what |
| `src/domino_tromino_tiling.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_domino_tromino_tiling.c` | Tests |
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

* [v2-linear-recurrence](../v2-linear-recurrence/README.md): Linear recurrence (`O(n)` time, `O(n)` space)
