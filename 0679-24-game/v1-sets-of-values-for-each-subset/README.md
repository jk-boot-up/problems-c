# 679. 24 Game — v1: Sets of values for each subset

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/24-game/)

## Problem

Four cards show numbers from 1 to 9. Return whether `+ - * /` and parentheses can combine all four to 24. Division is exact (not integer division); signs cannot be used as a unary minus, and digits cannot be joined.

**Example**
```
[4,1,8,7] → true   ((8 − 4) × (7 − 1))
[1,2,1,2] → false
```

**Constraints**
* exactly four cards

## Approach: Sets of values for each subset

> Compute all values that each subset of cards can produce.

**Combine subsets.** A set of cards is split into two parts in every way; each value of the first is combined with each value of the second. Fractions are stored as reduced pairs of whole numbers, so nothing is rounded.

* Time: **O(1)** — 15 subsets with a limited number of values.
* Space: **O(1)** — the sets of values.

## Project layout

| Path | Contents |
|------|----------|
| `src/twenty_four_game.h` | Interface, with who frees what |
| `src/twenty_four_game.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_twenty_four_game.c` | Tests |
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

* [v2-combine-two-numbers-at-a-time](../v2-combine-two-numbers-at-a-time/README.md): Combine two numbers at a time (`O(1)` time, `O(1)` space)
