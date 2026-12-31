# 309. Best Time to Buy and Sell Stock with Cooldown — v2: Three-state machine

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-with-cooldown/)

## Problem

You may trade as many times as you like, holding at most one share, but after selling you must wait one day (cooldown) before buying
again. Return the maximum profit.

**Example**
```
[1,2,3,0,2] → 3   (buy, sell, cooldown, buy, sell)
[1]         → 0
```

**Constraints**
* `1 <= prices.length <= 5000`

## Approach: Three-state machine

> Three states per day: holding a share, just sold (cooling down), or resting free to buy.

**State machine.** `hold = max(hold, rest - p)` (buy only from rest), `sold = hold + p` (sell today), `rest = max(rest, prevSold)`
(yesterday's sale finishes its cooldown). Use the previous day's values for all three.

* Time: **O(n)** — one pass.
* Space: **O(1)** — three numbers.

## Project layout

| Path | Contents |
|------|----------|
| `src/stock_with_cooldown.h` | Interface, with who frees what |
| `src/stock_with_cooldown.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_stock_with_cooldown.c` | Tests |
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

* [v1-recursion-over-the-days](../v1-recursion-over-the-days/README.md): Recursion over the days (`O(2ⁿ)` time, `O(n)` space)
