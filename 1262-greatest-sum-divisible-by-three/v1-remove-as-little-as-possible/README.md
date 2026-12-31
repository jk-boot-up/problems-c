# 1262. Greatest Sum Divisible by Three — v1: Remove as little as possible

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/greatest-sum-divisible-by-three/)

## Problem

Return the largest sum of elements of `nums` that is divisible by three (0 if nothing fits).

**Example**
```
[3,6,5,1,8] → 18
[4]         → 0
[1,2,3,4,4] → 12
```

**Constraints**
* `1 <= nums.length <= 4 * 10^4`

## Approach: Remove as little as possible

> Take everything, then repair the remainder with the smallest suitable numbers.

**Greedy.** If the total leaves remainder `r`, remove either the smallest number with remainder `r`, or the two smallest with remainder `3 - r`. Track the two smallest numbers for both remainders.

* Time: **O(n)** — one pass.
* Space: **O(1)** — four values.

## Project layout

| Path | Contents |
|------|----------|
| `src/greatest_sum_divisible_by_three.h` | Interface, with who frees what |
| `src/greatest_sum_divisible_by_three.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_greatest_sum_divisible_by_three.c` | Tests |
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

* [v2-best-sum-per-remainder](../v2-best-sum-per-remainder/README.md): Best sum per remainder (`O(n)` time, `O(1)` space)
