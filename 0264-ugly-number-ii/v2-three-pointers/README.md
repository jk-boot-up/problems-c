# 264. Ugly Number II — v2: Three pointers

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/ugly-number-ii/)

## Problem

Return the `n`-th ugly number (prime factors only 2, 3 and 5; the sequence starts `1, 2, 3, 4, 5, 6, 8, 9, 10, 12, …`).

**Example**
```
n = 10 → 12
n = 1  → 1
```

**Constraints**
* `1 <= n <= 1690`

## Approach: Three pointers

> Every ugly number is a smaller ugly number times 2, 3 or 5; merge those three sequences with three pointers.

**Merge three streams.** The sequence times 2, times 3 and times 5 are each sorted. Keep a pointer into the sequence for each factor. The
next ugly number is the smallest of the three candidates; advance **every** pointer that produced it, so duplicates such as `6 = 2·3 =
3·2` appear once.

* Time: **O(n)** — one step per number.
* Space: **O(n)** — the sequence.

## Project layout

| Path | Contents |
|------|----------|
| `src/ugly_number_ii.h` | Interface, with who frees what |
| `src/ugly_number_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_ugly_number_ii.c` | Tests |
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

* [v1-min-heap-with-a-seen-set](../v1-min-heap-with-a-seen-set/README.md): Min-heap with a seen set (`O(n log n)` time, `O(n)` space)
