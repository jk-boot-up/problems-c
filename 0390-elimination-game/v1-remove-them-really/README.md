# 390. Elimination Game — v1: Remove them really

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/elimination-game/)

## Problem

From the list `1 … n`, remove the first number and every second one after it, from left to right. Then do the same from right to left, and so on, until one number is left. Return it.

**Example**
```
n = 9 → 6
n = 1 → 1
```

**Constraints**
* `1 <= n <= 10^9`

## Approach: Remove them really

> Keep the list and build the next one in each round.

**Simulation.** A round from the right is a round on the reversed list. The lists get shorter by half, so the total work is `n + n/2 + n/4 + …`.

* Time: **O(n)** — less than `2n` steps together.
* Space: **O(n)** — the list.

## Project layout

| Path | Contents |
|------|----------|
| `src/elimination_game.h` | Interface, with who frees what |
| `src/elimination_game.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_elimination_game.c` | Tests |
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

* [v2-track-only-the-first-number](../v2-track-only-the-first-number/README.md): Track only the first number (`O(log n)` time, `O(1)` space)
