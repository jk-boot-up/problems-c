# 419. Battleships in a Board — v2: Count ship heads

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

## Approach: Count ship heads

> Count only the top-left cell of each ship: an X with no X above it and no X to its left.

**Heads only.** Every ship has exactly one cell with no ship cell directly above it or directly to its left: its top-left end. Count
those cells.

* Time: **O(mn)** — each cell looks only at its upper and left neighbour.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/battleships_in_board.h` | Interface, with who frees what |
| `src/battleships_in_board.c` | Solution |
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

* [v1-sink-each-ship](../v1-sink-each-ship/README.md): Sink each ship (`O(m · n)` time, `O(m · n)` space)
