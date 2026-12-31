# 994. Rotting Oranges — v2: Multi-source BFS

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Graph BFS &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/rotting-oranges/)

## Problem

In a grid, `0` is empty, `1` a fresh orange and `2` a rotten one. Every minute, fresh oranges next to (4-directionally) a rotten one
become rotten. Return the minutes until no fresh orange remains, or `-1` if that never happens.

**Example**
```
[[2,1,1],[1,1,0],[0,1,1]] → 4
[[2,1,1],[0,1,1],[1,0,1]] → -1
[[0,2]]                   → 0
```

**Constraints**
* `1 <= m, n <= 10`

## Approach: Multi-source BFS

> Multi-source BFS: all rotten oranges spread together, one minute per BFS level.

**BFS from every rotten orange at once.** Queue all rotten cells and count fresh ones. Each BFS level is one minute: rot the fresh
neighbours of the current level. At the end, any fresh orange left means `-1`.

* Time: **O(m·n)** — each cell is processed once.
* Space: **O(m·n)** — the queue.

## Project layout

| Path | Contents |
|------|----------|
| `src/rotting_oranges.h` | Interface, with who frees what |
| `src/rotting_oranges.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_rotting_oranges.c` | Tests |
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

* [v1-scan-the-grid-every-minute](../v1-scan-the-grid-every-minute/README.md): Scan the grid every minute (`O((m · n)²)` time, `O(1)` space)
