# 507. Perfect Number — v1: Add up divisor pairs

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Number Theory &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/perfect-number/)

## Problem

Return whether `num` equals the sum of its positive divisors without the number itself.

**Example**
```
28 → true   (1 + 2 + 4 + 7 + 14)
7  → false
```

**Constraints**
* `1 <= num <= 10^8`

## Approach: Add up divisor pairs

> Each divisor d up to the square root brings its partner num / d.

**Square root.** Start with 1. For every `d` from 2 with `d · d <= num` that divides the number, add `d` and `num / d`, but a square root only once.

* Time: **O(√num)** — at most 10^4 steps.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/perfect_number.h` | Interface, with who frees what |
| `src/perfect_number.c` | Solution |
| `tests/test_perfect_number.c` | Tests |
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

* [v2-euclid-s-formula](../v2-euclid-s-formula/README.md): Euclid's formula (`O(log num)` time, `O(1)` space)
