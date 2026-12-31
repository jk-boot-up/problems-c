# 474. Ones and Zeroes — v1: Memoized choice

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/ones-and-zeroes/)

## Problem

Return the size of the largest subset of the binary strings `strs` that has at most `m` zeros and `n` ones in total.

**Example**
```
["10","0001","111001","1","0"], m = 5, n = 3 → 4
["10","0","1"], m = 1, n = 1                 → 2
```

**Constraints**
* up to `600` strings with up to `100` characters, `1 <= m, n <= 100`

## Approach: Memoized choice

> Take or skip each string and store the results.

**Top down.** The state is the next string and the remaining zeros and ones. Only the states that can really occur are computed, but the memory grows with the number of strings.

* Time: **O(s · m · n)** — each state once.
* Space: **O(s · m · n)** — the stored states.

## Project layout

| Path | Contents |
|------|----------|
| `src/ones_and_zeroes.h` | Interface, with who frees what |
| `src/ones_and_zeroes.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_ones_and_zeroes.c` | Tests |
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

* [v2-knapsack-with-two-limits](../v2-knapsack-with-two-limits/README.md): Knapsack with two limits (`O(s · m · n)` time, `O(m · n)` space)
