# 441. Arranging Coins — v2: Binary search

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/arranging-coins/)

## Problem

Build a staircase from `n` coins in which row `i` has `i` coins. Return the number of complete rows.

**Example**
```
5 → 2
8 → 3
```

**Constraints**
* `1 <= n <= 2^31 - 1`

## Approach: Binary search

> The number of needed coins grows with k, so search for the last k that fits.

**Search the answer.** Halve the range of `k` and compare `k(k + 1) / 2` with `n`, using `long long`.

* Time: **O(log n)** — halving.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/arranging_coins.h` | Interface, with who frees what |
| `src/arranging_coins.c` | Solution |
| `tests/test_arranging_coins.c` | Tests |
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

* [v1-build-row-by-row](../v1-build-row-by-row/README.md): Build row by row (`O(√n)` time, `O(1)` space)
* [v3-solve-the-quadratic-equation](../v3-solve-the-quadratic-equation/README.md): Solve the quadratic equation (`O(1)` time, `O(1)` space)
