# 829. Consecutive Numbers Sum — v1: Try every length

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/consecutive-numbers-sum/)

## Problem

Return in how many ways `n` can be written as a sum of consecutive positive integers (a single number counts as well).

**Example**
```
5  → 2   (5, 2 + 3)
9  → 3   (9, 4 + 5, 2 + 3 + 4)
15 → 4
```

**Constraints**
* `1 <= n <= 10^9`

## Approach: Try every length

> For each number of terms, check whether the first term is a whole number.

**Solve for the first term.** `k` terms starting at `a` give `k·a + k(k - 1)/2`. So `n - k(k - 1)/2` must be positive and divisible by `k`. The number of terms is at most about √(2n).

* Time: **O(√n)** — all possible lengths.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/consecutive_numbers_sum.h` | Interface, with who frees what |
| `src/consecutive_numbers_sum.c` | Solution |
| `tests/test_consecutive_numbers_sum.c` | Tests |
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

* [v2-count-odd-divisors](../v2-count-odd-divisors/README.md): Count odd divisors (`O(√n)` time, `O(1)` space)
