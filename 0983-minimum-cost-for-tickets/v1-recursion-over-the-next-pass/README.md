# 983. Minimum Cost For Tickets — v1: Recursion over the next pass

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-cost-for-tickets/)

## Problem

You travel on the given `days` of a year (1 to 365, increasing). A 1-day, 7-day and 30-day pass cost `costs[0]`, `costs[1]` and `costs[2]`. Return the minimum cost to cover all days.

**Example**
```
days = [1,4,6,7,8,20], costs = [2,7,15]                  → 11
days = [1,2,3,4,5,6,7,8,9,10,30,31], costs = [2,7,15]    → 17
```

**Constraints**
* `1 <= days.length <= 365`

## Approach: Recursion over the next pass

> At the first uncovered day, try all three passes and recurse.

**Try every pass.** From travel day `i`, buy each pass, skip the days it covers and solve the rest. Without a cache the same suffix is solved again and again.

* Time: **O(3^n)** — three choices per travel day.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/min_cost_for_tickets.h` | Interface, with who frees what |
| `src/min_cost_for_tickets.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_min_cost_for_tickets.c` | Tests |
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

* [v2-dp-over-travel-days](../v2-dp-over-travel-days/README.md): DP over travel days (`O(n)` time, `O(n)` space)
