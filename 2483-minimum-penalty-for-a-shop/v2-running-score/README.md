# 2483. Minimum Penalty for a Shop — v2: Running score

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

## Approach: Running score

> Moving the closing time past an hour with customers lowers the penalty by 1, past an empty one raises it.

**Only differences matter.** The penalty for closing at hour 0 is unknown but not needed. Staying open for one more `Y` improves it by 1, one more `N` worsens it by 1. So look for the first prefix with the largest score `#Y - #N`.

* Time: **O(n)** — one pass.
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

* [v1-penalty-for-every-hour](../v1-penalty-for-every-hour/README.md): Penalty for every hour (`O(n²)` time, `O(1)` space)
