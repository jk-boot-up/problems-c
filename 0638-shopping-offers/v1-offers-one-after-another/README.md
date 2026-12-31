# 638. Shopping Offers — v1: Offers one after another

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/shopping-offers/)

## Problem

`price[i]` is the price of one piece of item `i`. An offer contains numbers of pieces and, as its last entry, a price; it can be used any number of times. Buy exactly `needs` and return the lowest price.

**Example**
```
price = [2,5], special = [[3,0,5],[1,2,10]], needs = [3,2]               → 14
price = [2,3,4], special = [[1,1,0,4],[2,2,1,9]], needs = [1,2,1]        → 11
```

**Constraints**
* up to `6` items with needs up to `10`, up to `100` offers

## Approach: Offers one after another

> Decide for each offer how often it is used.

**Backtracking without memory.** Go through the offers in a fixed order: use the current one again or go on to the next. Every combination is tried only once, but equal needs are still computed repeatedly.

* Time: **O(k)** — `k` is the number of possible combinations of offers, which can grow exponentially.
* Space: **O(n · d)** — recursion depth `d` with the needs of `n` items.

## Project layout

| Path | Contents |
|------|----------|
| `src/shopping_offers.h` | Interface, with who frees what |
| `src/shopping_offers.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_shopping_offers.c` | Tests |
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

* [v2-memoize-the-remaining-needs](../v2-memoize-the-remaining-needs/README.md): Memoize the remaining needs (`O(11^n · s · n)` time, `O(11^n)` space)
