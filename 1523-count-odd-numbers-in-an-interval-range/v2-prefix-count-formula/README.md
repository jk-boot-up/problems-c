# 1523. Count Odd Numbers in an Interval Range — v2: Prefix count formula

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-odd-numbers-in-an-interval-range/)

## Problem

Return how many odd numbers lie in `[low, high]` (inclusive).

**Example**
```
low = 3, high = 7  → 3   (3, 5, 7)
low = 8, high = 10 → 1   (9)
```

**Constraints**
* `0 <= low <= high <= 10^9`

## Approach: Prefix count formula

> There are (x + 1) / 2 odd numbers in [0, x]; subtract the count below low.

**Prefix counts.** The odd numbers in `[0, x]` number `(x + 1) / 2` (integer division), and those in `[0, low - 1]` number `low / 2`. The
difference is the answer.

* Time: **O(1)** — two divisions.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_odds_in_range.h` | Interface, with who frees what |
| `src/count_odds_in_range.c` | Solution |
| `tests/test_count_odds_in_range.c` | Tests |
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

* [v1-count-one-by-one](../v1-count-one-by-one/README.md): Count one by one (`O(n)` time, `O(1)` space)
