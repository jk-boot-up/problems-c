# 1169. Invalid Transactions — v2: Window of 60 minutes per name

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/invalid-transactions/)

## Problem

A transaction `"name,time,amount,city"` is possibly invalid if its amount is over 1000, or if the same name has a transaction in another city at most 60 minutes away. Return all possibly invalid ones in any order.

**Example**
```
["alice,20,800,mtv","alice,50,100,beijing"] → both
["alice,20,800,mtv","alice,50,1200,mtv"]    → ["alice,50,1200,mtv"]
```

**Constraints**
* up to `1000` transactions

## Approach: Window of 60 minutes per name

> Sort each person's transactions by time; a transaction is suspicious if its 60-minute neighbourhood holds a second city.

**Count cities in a window.** Group by name and sort by time. For each transaction, the window contains all of this person's transactions within 60 minutes before and after. A map counts the cities inside; two or more cities mean the transaction conflicts with some other. Both window ends only move forward.

* Time: **O(n log n)** — sorting; the windows are linear.
* Space: **O(n)** — groups and counts.

## Project layout

| Path | Contents |
|------|----------|
| `src/invalid_transactions.h` | Interface, with who frees what |
| `src/invalid_transactions.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_invalid_transactions.c` | Tests |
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

* [v1-compare-all-pairs](../v1-compare-all-pairs/README.md): Compare all pairs (`O(n²)` time, `O(n)` space)
