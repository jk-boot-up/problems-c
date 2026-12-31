# 172. Factorial Trailing Zeroes — v2: Count factors of five

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/factorial-trailing-zeroes/)

## Problem

Return the number of trailing zeroes in `n!`.

**Example**
```
3 → 0 (6),   5 → 1 (120),   0 → 0,   25 → 6
```

**Constraints**
* `0 <= n <= 10^4`

**Follow-up:** logarithmic time.

## Approach: Count factors of five

> Each trailing zero needs a factor 10 = 2 × 5, and 5s are the scarce factor, so count the 5s in n!.

**Legendre's formula for 5.** Multiples of 5 contribute one factor of 5, multiples of 25 another, multiples of 125 another, and so on:
the answer is `n/5 + n/25 + n/125 + …`, computed by repeatedly dividing by 5.

* Time: **O(log n)** — about log₅ n divisions.
* Space: **O(1)** — a counter.

## Project layout

| Path | Contents |
|------|----------|
| `src/factorial_trailing_zeroes.h` | Interface, with who frees what |
| `src/factorial_trailing_zeroes.c` | Solution |
| `tests/test_factorial_trailing_zeroes.c` | Tests |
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

* [v1-count-the-fives-of-each-number](../v1-count-the-fives-of-each-number/README.md): Count the fives of each number (`O(n)` time, `O(1)` space)
