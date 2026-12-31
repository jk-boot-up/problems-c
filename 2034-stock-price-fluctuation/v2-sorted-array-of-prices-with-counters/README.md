# 2034. Stock Price Fluctuation — v2: Sorted array of prices with counters

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Design &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/stock-price-fluctuation/)

## Problem

Records `(timestamp, price)` arrive in any order; a later record for the same timestamp corrects the earlier one. Support `update`, `current()` (price at the latest timestamp), `maximum()` and `minimum()`.

**Example**
```
update(1,10), update(2,5), current() → 5, maximum() → 10
update(1,3), maximum() → 5, update(4,2), minimum() → 2
```

**Constraints**
* up to `10^5` calls

## Approach: Sorted array of prices with counters

> Remove the old price of a corrected record from a sorted array.

**Two structures.** A hash map gives the price for a timestamp. A sorted array holds each price with the number of its timestamps; a binary search finds it: a correction lowers the count of the old price and raises that of the new one. The first and the last price are the extremes.

* Time: **O(n)** — per `update` in the worst case: the search takes O(log n), but a new price shifts the larger ones with `memmove`. All queries take O(1).
* Space: **O(n)** — one entry per timestamp.

## Project layout

| Path | Contents |
|------|----------|
| `src/stock_price.h` | Interface, with who frees what |
| `src/stock_price.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_stock_price.c` | Tests |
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

* [v1-two-heaps-with-lazy-removal](../v1-two-heaps-with-lazy-removal/README.md): Two heaps with lazy removal (`O(log n)` time, `O(u)` space)
