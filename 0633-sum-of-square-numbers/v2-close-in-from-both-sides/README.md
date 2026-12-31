# 633. Sum of Square Numbers — v2: Close in from both sides

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sum-of-square-numbers/)

## Problem

Return whether there are integers `a` and `b` with `a² + b² = c`.

**Example**
```
5 → true   (1 + 4)
3 → false
```

**Constraints**
* `0 <= c <= 2^31 - 1`

## Approach: Close in from both sides

> Compare the sum of squares with c and move the pointer that brings it closer.

**Two pointers.** Start with `a = 0` and `b = ⌊√c⌋`. If the sum is too small, only a larger `a` helps; if too large, only a smaller `b`. No possible pair is skipped. The sum needs `long long`.

* Time: **O(√c)** — one of the pointers moves in each step.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/sum_of_square_numbers.h` | Interface, with who frees what |
| `src/sum_of_square_numbers.c` | Solution |
| `tests/test_sum_of_square_numbers.c` | Tests |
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

* [v1-check-the-prime-factors](../v1-check-the-prime-factors/README.md): Check the prime factors (`O(√c)` time, `O(1)` space)
