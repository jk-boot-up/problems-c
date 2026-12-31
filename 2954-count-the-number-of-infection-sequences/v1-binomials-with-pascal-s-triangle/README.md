# 2954. Count the Number of Infection Sequences — v1: Binomials with Pascal's triangle

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-the-number-of-infection-sequences/)

## Problem

`n` people stand in a line; those at the sorted positions `sick` are infected. In each step, one healthy person next to an infected one is infected. Return the number of different orders, modulo `10^9 + 7`.

**Example**
```
n = 5, sick = [0,4] → 4
n = 4, sick = [1]   → 3
```

**Constraints**
* `2 <= n <= 10^5`

## Approach: Binomials with Pascal's triangle

> Merge the gaps one after the other; each merge is a binomial coefficient.

**No modular division.** Going through the gaps, the places for a gap of length `g` among all `t` steps so far, itself included, can be chosen in `C(t, g)` ways. Each row of Pascal's triangle needs only additions. Gaps are processed in order, so the row number `t` only grows.

* Time: **O(n²)** — up to `n` rows of the triangle.
* Space: **O(n)** — one row.

## Project layout

| Path | Contents |
|------|----------|
| `src/infection_sequences.h` | Interface, with who frees what |
| `src/infection_sequences.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_infection_sequences.c` | Tests |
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

* [v2-mix-the-gaps-double-the-inner-ones](../v2-mix-the-gaps-double-the-inner-ones/README.md): Mix the gaps, double the inner ones (`O(n)` time, `O(n)` space)
