# 1390. Four Divisors — v1: Trial division

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Number Theory &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/four-divisors/)

## Problem

Return the sum of all divisors of those numbers in `nums` that have exactly four divisors.

**Example**
```
[21,4,7]    → 32   (1 + 3 + 7 + 21)
[21,21]     → 64
[1,2,3,4,5] → 0
```

**Constraints**
* `1 <= nums.length <= 10^4`, `1 <= nums[i] <= 10^5`

## Approach: Trial division

> Find the divisor pairs of each number up to its square root.

**Pairs of divisors.** Besides 1 and the number itself, there must be exactly one more pair `d · e` with `d ≠ e`. Stop when a second one appears.

* Time: **O(n · √V)** — up to 316 divisions per number.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/four_divisors.h` | Interface, with who frees what |
| `src/four_divisors.c` | Solution |
| `tests/test_four_divisors.c` | Tests |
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

* [v2-sieve-of-divisor-sums](../v2-sieve-of-divisor-sums/README.md): Sieve of divisor sums (`O(V log V + n)` time, `O(V)` space)
