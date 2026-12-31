# 529. Minesweeper — v2: DFS from the click

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph DFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minesweeper/)

## Problem

`M` is a hidden mine, `E` a hidden empty cell. Clicking a mine turns it into `X`. Clicking an empty cell shows the number of mines around it (`1`–`8`), or `B` if there are none; in that case all hidden neighbours are revealed in the same way. Return the board after one click.

**Example**
```
EEEEE         B1E1B
EEMEE  click  B1M1B
EEEEE  (3,0)  B111B
EEEEE   →     BBBBB
```

**Constraints**
* `1 <= m, n <= 50`

## Approach: DFS from the click

> Reveal a cell; only if there is no mine around it, go on to its eight neighbours.

**Flood fill with a stop rule.** Count the mines in the eight neighbours. If there are any, write the digit and stop there. Otherwise write `B` and continue with every hidden neighbour. Revealed cells are no longer `E`, so nothing is visited twice.

* Time: **O(m · n)** — each cell once, eight neighbours each.
* Space: **O(m · n)** — recursion depth in the worst case.

## Project layout

| Path | Contents |
|------|----------|
| `src/minesweeper.h` | Interface, with who frees what |
| `src/minesweeper.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_minesweeper.c` | Tests |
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

* [v1-bfs-with-a-queue](../v1-bfs-with-a-queue/README.md): BFS with a queue (`O(m · n)` time, `O(m · n)` space)
