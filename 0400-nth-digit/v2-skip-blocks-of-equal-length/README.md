# 400. Nth Digit — v2: Skip blocks of equal length

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/nth-digit/)

## Problem

Return the `n`-th digit of the sequence `1, 2, 3, …, 9, 10, 11, …` written without gaps.

**Example**
```
3  → 3
11 → 0   (the 0 of 10)
```

**Constraints**
* `1 <= n <= 2^31 - 1`

## Approach: Skip blocks of equal length

> There are 9 numbers with one digit, 90 with two, 900 with three, and so on.

**Three steps.** Subtract the blocks `9 · 1`, `90 · 2`, `900 · 3`, … while `n` lies behind them. In the remaining block of numbers with `d` digits, the number is `first + (n - 1) / d`, and the digit in it has the index `(n - 1) % d`.

* Time: **O(log n)** — at most nine blocks.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/nth_digit.h` | Interface, with who frees what |
| `src/nth_digit.c` | Solution |
| `tests/test_nth_digit.c` | Tests |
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

* [v1-go-through-the-numbers](../v1-go-through-the-numbers/README.md): Go through the numbers (`O(n)` time, `O(1)` space)
