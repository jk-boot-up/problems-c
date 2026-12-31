# 1342. Number of Steps to Reduce a Number to Zero — v1: Simulation

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-steps-to-reduce-a-number-to-zero/)

## Problem

Repeatedly halve `num` if it is even, or subtract 1 if it is odd, until it is 0. Return the number of steps.

**Example**
```
14 → 6,   8 → 4,   123 → 12
```

**Constraints**
* `0 <= num <= 10^6`

## Approach: Simulation

> Each 1 bit costs a subtraction, and every bit except the top one costs a halving.

**Simulate.** At most about 2·log₂(num) steps. (Equivalently: bit length − 1 + number of 1 bits.)

* Time: **O(log n)** — number of bits.
* Space: **O(1)** — a counter.

## Project layout

| Path | Contents |
|------|----------|
| `src/steps_to_zero.h` | Interface, with who frees what |
| `src/steps_to_zero.c` | Solution |
| `tests/test_steps_to_zero.c` | Tests |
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

* [v2-read-the-bits](../v2-read-the-bits/README.md): Read the bits (`O(1)` time, `O(1)` space)
