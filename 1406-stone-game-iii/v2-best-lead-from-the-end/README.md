# 1406. Stone Game III — v2: Best lead from the end

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/stone-game-iii/)

## Problem

Stones with values (also negative ones) lie in a row. Alice and Bob take turns, Alice first; each takes 1, 2 or 3 stones from the front. Both play as well as possible. Return `"Alice"`, `"Bob"` or `"Tie"`.

**Example**
```
[1,2,3,7]  → "Bob"
[1,2,3,-9] → "Alice"
[1,2,3,6]  → "Tie"
```

**Constraints**
* `1 <= n <= 5 * 10^4`

## Approach: Best lead from the end

> For each position, compute how far ahead the player to move can get.

**Difference instead of two scores.** `lead(i)` is the best difference for the player who moves at stone `i`. After taking some stones, the opponent has `lead(j)`, which counts against you: `taken - lead(j)`. Only the next three values are needed.

* Time: **O(n)** — three choices per position.
* Space: **O(1)** — three values.

## Project layout

| Path | Contents |
|------|----------|
| `src/stone_game_three.h` | Interface, with who frees what |
| `src/stone_game_three.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_stone_game_three.c` | Tests |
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

* [v1-plain-recursion](../v1-plain-recursion/README.md): Plain recursion (`O(3^n)` time, `O(n)` space)
