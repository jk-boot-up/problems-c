# 485. Max Consecutive Ones — v2: Running count

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/max-consecutive-ones/)

## Problem

Return the maximum number of consecutive `1`s in a binary array.

**Example**
```
[1,1,0,1,1,1] → 3,   [1,0,1,1,0,1] → 2
```

**Constraints**
* `1 <= n <= 10^5`

## Approach: Running count

> Count the current run of 1s, reset on 0, and remember the longest run.

**One pass.** `run = x == 1 ? run + 1 : 0`; track the maximum.

* Time: **O(n)** — one pass.
* Space: **O(1)** — two counters.

## Project layout

| Path | Contents |
|------|----------|
| `src/max_consecutive_ones.h` | Interface, with who frees what |
| `src/max_consecutive_ones.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_max_consecutive_ones.c` | Tests |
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

* [v1-count-from-each-index](../v1-count-from-each-index/README.md): Count from each index (`O(n²)` time, `O(1)` space)
