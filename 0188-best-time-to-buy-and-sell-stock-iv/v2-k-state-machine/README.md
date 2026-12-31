# 188. Best Time to Buy and Sell Stock IV — v2: k-state machine

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/best-time-to-buy-and-sell-stock-iv/)

## Problem

You may complete **at most `k`** transactions (buy then sell, never holding two shares). Return the maximum profit.

**Example**
```
k = 2, prices = [2,4,1]         → 2
k = 2, prices = [3,2,6,5,0,3]   → 7
```

**Constraints**
* `1 <= k <= 100`; `1 <= prices.length <= 1000`

## Approach: k-state machine

> Generalize the two-trade state machine to k trades: buy[t] and sell[t] for t = 1..k.

**Arrays of states.** For each price and each `t = 1..k`: `buy[t] = max(buy[t], sell[t-1] - p)` and `sell[t] = max(sell[t], buy[t] + p)`.
If `k >= n/2`, the limit never binds, so simply add every positive daily rise (as in Stock II).

* Time: **O(n·k)** — k state updates per day.
* Space: **O(k)** — two arrays of size k + 1.

## Project layout

| Path | Contents |
|------|----------|
| `src/best_time_to_buy_and_sell_stock_iv.h` | Interface, with who frees what |
| `src/best_time_to_buy_and_sell_stock_iv.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_best_time_to_buy_and_sell_stock_iv.c` | Tests |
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

* [v1-table-of-trades-and-days](../v1-table-of-trades-and-days/README.md): Table of trades and days (`O(n · k)` time, `O(n · k)` space)
