# 2169. Count Operations to Obtain Zero — v2: Euclid's algorithm

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-operations-to-obtain-zero/)

## Problem

In each operation, subtract the smaller number from the larger one (`num2` from `num1` if they are equal). Return the number of operations until one of them is 0.

**Example**
```
2, 3   → 3
10, 10 → 1
```

**Constraints**
* `0 <= num1, num2 <= 10^5`

## Approach: Euclid's algorithm

> Subtracting the same number again and again is a division.

**Whole blocks.** The smaller number can be subtracted `a / b` times before the roles change; `a % b` is left. This is exactly the algorithm for the greatest common divisor, with the quotients added up.

* Time: **O(log min(a, b))** — the smaller number is at least halved every two steps.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/operations_to_zero.h` | Interface, with who frees what |
| `src/operations_to_zero.c` | Solution |
| `tests/test_operations_to_zero.c` | Tests |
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

* [v1-subtract-step-by-step](../v1-subtract-step-by-step/README.md): Subtract step by step (`O(max(a, b))` time, `O(1)` space)
