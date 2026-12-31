# 2380. Time Needed to Rearrange a Binary String — v1: Replace second by second

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/time-needed-to-rearrange-a-binary-string/)

## Problem

In one second, every occurrence of `"01"` is replaced by `"10"` at the same time. Return after how many seconds no `"01"` is left.

**Example**
```
"0110101" → 4
"11100"   → 0
```

**Constraints**
* `1 <= s.length <= 1000`

## Approach: Replace second by second

> Let one pass over the text do the simultaneous step until nothing changes.

**Simulation.** The search with `strstr` goes from left to right and continues behind a replaced pair, which is exactly the simultaneous step.

* Time: **O(n²)** — up to `n` seconds with one pass each.
* Space: **O(n)** — the current string.

## Project layout

| Path | Contents |
|------|----------|
| `src/rearrange_binary_string.h` | Interface, with who frees what |
| `src/rearrange_binary_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_rearrange_binary_string.c` | Tests |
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

* [v2-arrival-time-of-each-one](../v2-arrival-time-of-each-one/README.md): Arrival time of each one (`O(n)` time, `O(1)` space)
