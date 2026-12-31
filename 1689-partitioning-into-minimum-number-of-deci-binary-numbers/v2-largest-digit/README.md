# 1689. Partitioning Into Minimum Number Of Deci-Binary Numbers — v2: Largest digit

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/partitioning-into-minimum-number-of-deci-binary-numbers/)

## Problem

A deci-binary number has only the digits 0 and 1 and no leading zeros. Return the smallest count of such numbers with the sum `n` (given as text).

**Example**
```
"32"    → 3   (10 + 11 + 11)
"82734" → 8
```

**Constraints**
* up to `10^5` digits

## Approach: Largest digit

> Each deci-binary number adds at most 1 to every place, so the largest digit decides.

**Lower limit that is reached.** A digit `d` needs at least `d` numbers with a 1 in this place. With as many numbers as the largest digit, all places can be filled independently: number `i` has a 1 wherever the digit is at least `i`.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/deci_binary_partition.h` | Interface, with who frees what |
| `src/deci_binary_partition.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_deci_binary_partition.c` | Tests |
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

* [v1-subtract-the-numbers-really](../v1-subtract-the-numbers-really/README.md): Subtract the numbers really (`O(n)` time, `O(n)` space)
