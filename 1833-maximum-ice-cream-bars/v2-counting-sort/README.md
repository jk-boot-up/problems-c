# 1833. Maximum Ice Cream Bars — v2: Counting sort

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-ice-cream-bars/)

## Problem

`costs[i]` is the price of a bar. Return the largest number of bars that can be bought with `coins` coins.

**Example**
```
[1,3,2,4,1], coins = 7    → 4
[10,6,8,7,7,8], coins = 5 → 0
[1,6,3,1,2,5], coins = 20 → 6
```

**Constraints**
* `1 <= costs.length, costs[i] <= 10^5`, `1 <= coins <= 10^8`

## Approach: Counting sort

> Buy the cheapest bars first; count the prices instead of sorting them.

**Greedy.** Replacing a bar by a cheaper one never hurts, so the cheapest ones are always a best choice. Count how often each price occurs. For rising prices, buy as many as possible at once: limited by the number of bars and by the coins left.

* Time: **O(n + P)** — `P` is the highest price.
* Space: **O(P)** — one counter per price.

## Project layout

| Path | Contents |
|------|----------|
| `src/ice_cream_bars.h` | Interface, with who frees what |
| `src/ice_cream_bars.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_ice_cream_bars.c` | Tests |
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

* [v1-sort-the-prices](../v1-sort-the-prices/README.md): Sort the prices (`O(n log n)` time, `O(n)` space)
