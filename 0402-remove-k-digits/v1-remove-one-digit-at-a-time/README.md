# 402. Remove K Digits — v1: Remove one digit at a time

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Monotonic Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/remove-k-digits/)

## Problem

Given a non-negative integer as a string `num` and an integer `k`, remove `k` digits so the remaining number is as small as possible.
Return it without leading zeros (`"0"` if nothing is left).

**Example**
```
num = "1432219", k = 3 → "1219"
num = "10200",   k = 1 → "200"
num = "10",      k = 2 → "0"
```

**Constraints**
* `1 <= k <= num.length <= 10^5`; `num` has no leading zeros except `"0"` itself

## Approach: Remove one digit at a time

> Delete the first digit that is larger than its right neighbour, k times.

**Greedy rule, repeated.** With equal length, the front digits matter most. The number gets smallest if the first digit with a smaller successor disappears; without one, remove the last digit. Each round searches from the beginning.

* Time: **O(k · n)** — one search and one deletion per round.
* Space: **O(n)** — the digits.

## Project layout

| Path | Contents |
|------|----------|
| `src/remove_k_digits.h` | Interface, with who frees what |
| `src/remove_k_digits.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_remove_k_digits.c` | Tests |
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

* [v2-monotonic-increasing-stack](../v2-monotonic-increasing-stack/README.md): Monotonic increasing stack (`O(n)` time, `O(n)` space)
