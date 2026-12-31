# 2303. Calculate Amount Paid in Taxes — v2: Bracket by bracket

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Simulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/calculate-amount-paid-in-taxes/)

## Problem

`brackets[i] = [upper, percent]`, sorted by upper limit: the income above the previous limit and up to `upper` is taxed with `percent`. Return the tax for `income`.

**Example**
```
[[3,50],[7,10],[12,25]], income = 10 → 2.65   (1.5 + 0.4 + 0.75)
[[1,0],[4,25],[5,50]], income = 2    → 0.25
```

**Constraints**
* up to `100` brackets, `income <= 1000`

## Approach: Bracket by bracket

> Each bracket taxes only the part of the income between its limits.

**One pass.** In each bracket, `min(upper, income) - lower` is taxed. Stop when the income is used up. Adding whole numbers of percent and dividing at the end avoids rounding errors.

* Time: **O(b)** — `b` brackets.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/calculate_tax.h` | Interface, with who frees what |
| `src/calculate_tax.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_calculate_tax.c` | Tests |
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

* [v1-changes-of-the-rate](../v1-changes-of-the-rate/README.md): Changes of the rate (`O(b)` time, `O(1)` space)
