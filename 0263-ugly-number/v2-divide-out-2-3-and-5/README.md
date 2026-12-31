# 263. Ugly Number — v2: Divide out 2, 3 and 5

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/ugly-number/)

## Problem

An **ugly number** is a positive integer whose only prime factors are 2, 3 and 5. Return `true` if `n` is ugly. (1 counts as ugly.)

**Example**
```
6  → true   (2 × 3)
1  → true
14 → false  (has the factor 7)
```

**Constraints**
* `-2^31 <= n <= 2^31 - 1`

## Approach: Divide out 2, 3 and 5

> Divide out every 2, 3 and 5; an ugly number is left with 1.

**Strip the allowed factors.** Non-positive numbers are not ugly. Otherwise divide by 2 while possible, then 3, then 5. Only 1 remains if
no other prime was present.

* Time: **O(log n)** — each division at least halves… or thirds… the number.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/ugly_number.h` | Interface, with who frees what |
| `src/ugly_number.c` | Solution |
| `tests/test_ugly_number.c` | Tests |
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

* [v1-find-all-prime-factors](../v1-find-all-prime-factors/README.md): Find all prime factors (`O(√n)` time, `O(1)` space)
