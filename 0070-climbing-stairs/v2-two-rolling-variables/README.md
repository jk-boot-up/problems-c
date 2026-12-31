# 70. Climbing Stairs — v2: Two rolling variables

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/climbing-stairs/)

## Problem

You climb a staircase of `n` steps, taking 1 or 2 steps at a time. In how many distinct ways can you reach the top?

**Example**
```
n = 2 → 2 (1+1, 2),   n = 3 → 3 (1+1+1, 1+2, 2+1)
```

**Constraints**
* `1 <= n <= 45`

## Approach: Two rolling variables

> ways(n) = ways(n − 1) + ways(n − 2): the last move was either one step or two.

**Fibonacci recurrence.** `ways(1) = 1`, `ways(2) = 2`, and `ways(i) = ways(i-1) + ways(i-2)`. Only the last two values are needed.

* Time: **O(n)** — one loop.
* Space: **O(1)** — two variables.

## Project layout

| Path | Contents |
|------|----------|
| `src/climbing_stairs.h` | Interface, with who frees what |
| `src/climbing_stairs.c` | Solution |
| `tests/test_climbing_stairs.c` | Tests |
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

* [v1-memoized-recursion](../v1-memoized-recursion/README.md): Memoized recursion (`O(n)` time, `O(n)` space)
