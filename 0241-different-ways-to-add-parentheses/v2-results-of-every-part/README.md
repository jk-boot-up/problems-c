# 241. Different Ways to Add Parentheses — v2: Results of every part

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Divide & Conquer &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/different-ways-to-add-parentheses/)

## Problem

An expression consists of numbers and the operators `+`, `-`, `*`. Return the results of all possible ways to set parentheses, in any order.

**Example**
```
"2-1-1"   → [0,2]
"2*3-4*5" → [-34,-14,-10,-10,10]
```

**Constraints**
* up to `20` characters

## Approach: Results of every part

> Any operator can be the last one; combine all results of its left and right side.

**Interval DP.** Separate numbers and operators. `ways[i][j]` holds all results of the numbers `i … j`. For each operator between them as the last one, combine every left result with every right one. Short intervals come first, so each is computed only once.

* Time: **O(4^n / √n)** — `n` operators: the number of results is a Catalan number.
* Space: **O(4^n / √n)** — the stored results.

## Project layout

| Path | Contents |
|------|----------|
| `src/ways_to_compute.h` | Interface, with who frees what |
| `src/ways_to_compute.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_ways_to_compute.c` | Tests |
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

* [v1-cut-the-text-at-every-operator](../v1-cut-the-text-at-every-operator/README.md): Cut the text at every operator (`O(4^n)` time, `O(4^n / √n)` space)
