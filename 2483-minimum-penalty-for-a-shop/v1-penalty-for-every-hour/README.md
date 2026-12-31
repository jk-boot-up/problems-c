# 2483. Minimum Penalty for a Shop — v1: Penalty for every hour

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-penalty-for-a-shop/)

## Problem

`customers[i]` is `Y` if customers come in hour `i`, otherwise `N`. If the shop closes at hour `j`, each open hour without customers and each closed hour with customers costs 1. Return the earliest hour with the lowest penalty.

**Example**
```
"YYNY"  → 2
"NNNNN" → 0
"YYYY"  → 4
```

**Constraints**
* `1 <= customers.length <= 10^5`

## Approach: Penalty for every hour

> Count the wrong hours for each closing time.

**Definition.** For closing hour `j`, count the `N` before `j` and the `Y` from `j` on.

* Time: **O(n²)** — a pass for each of the `n + 1` hours.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/best_closing_time.h` | Interface, with who frees what |
| `src/best_closing_time.c` | Solution |
| `tests/test_best_closing_time.c` | Tests |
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

* [v2-running-score](../v2-running-score/README.md): Running score (`O(n)` time, `O(1)` space)
