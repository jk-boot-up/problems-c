# 1491. Average Salary Excluding the Minimum and Maximum Salary — v1: Sort first

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/average-salary-excluding-the-minimum-and-maximum-salary/)

## Problem

Given unique salaries, return the average excluding the minimum and the maximum salary.

**Example**
```
[4000,3000,1000,2000] → 2500.0
[1000,2000,3000]      → 2000.0
```

**Constraints**
* `3 <= salary.length <= 100`

## Approach: Sort first

> After sorting, skip the first and the last salary.

**Sorting.** The smallest and the largest value stand at the ends. The complete order is more than needed.

* Time: **O(n log n)** — sorting.
* Space: **O(1)** — sorted in place; the sort needs O(log n) of stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/average_salary.h` | Interface, with who frees what |
| `src/average_salary.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_average_salary.c` | Tests |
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

* [v2-single-pass](../v2-single-pass/README.md): Single pass (`O(n)` time, `O(1)` space)
