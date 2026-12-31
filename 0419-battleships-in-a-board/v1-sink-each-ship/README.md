# 419. Battleships in a Board — v1: Sink each ship

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Matrix &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/battleships-in-a-board/)

## Problem

A board of `'X'` (ship) and `'.'` (water) holds straight horizontal or vertical ships, never touching each other. Count the ships in one
pass, using O(1) extra memory and without modifying the board.

**Example**
```
X . . X
. . . X    → 2
. . . X
```

**Constraints**
* `1 <= m, n <= 200`

## Approach: Sink each ship

> Find a ship, count it and mark all of its cells.

**Flood fill.** This also works for ships of any shape. Here, it needs more than necessary: a copy of the marks and a visit of every ship cell from its neighbours.

* Time: **O(m · n)** — each cell is marked at most once.
* Space: **O(m · n)** — the marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/battleships_in_board.h` | Interface, with who frees what |
| `src/battleships_in_board.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_battleships_in_board.c` | Tests |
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

* [v2-count-ship-heads](../v2-count-ship-heads/README.md): Count ship heads (`O(mn)` time, `O(1)` space)
