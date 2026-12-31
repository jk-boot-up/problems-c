# 1502. Can Make Arithmetic Progression From Sequence — v2: Put each number at its place

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/can-make-arithmetic-progression-from-sequence/)

## Problem

Return whether the numbers can be reordered so that all neighbours have the same difference.

**Example**
```
[3,5,1] → true
[1,2,4] → false
```

**Constraints**
* `2 <= arr.length <= 1000`

## Approach: Put each number at its place

> Minimum and maximum determine the step, and the step determines the index of every number.

**Cyclic placement.** The step is `(max - min) / (n - 1)` and must be a whole number. The number `x` belongs to index `(x - min) / step`; the division must work out without a remainder. Swap numbers to their places; if an equal number is already there, a duplicate has been found.

* Time: **O(n)** — each swap puts one number at its final place.
* Space: **O(n)** — the copy in which the numbers are swapped.

## Project layout

| Path | Contents |
|------|----------|
| `src/arithmetic_progression.h` | Interface, with who frees what |
| `src/arithmetic_progression.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_arithmetic_progression.c` | Tests |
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

* [v1-sort-and-compare](../v1-sort-and-compare/README.md): Sort and compare (`O(n log n)` time, `O(n)` space)
