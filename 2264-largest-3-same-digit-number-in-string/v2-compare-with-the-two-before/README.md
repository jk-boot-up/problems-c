# 2264. Largest 3-Same-Digit Number in String — v2: Compare with the two before

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/largest-3-same-digit-number-in-string/)

## Problem

A good integer is a substring of three equal digits. Return the largest one as a string, or `""`.

**Example**
```
"6777133339" → "777"
"2300019"    → "000"
"42352338"   → ""
```

**Constraints**
* `3 <= num.length <= 1000`

## Approach: Compare with the two before

> Three equal neighbours are found with one comparison at each position.

**One pass.** At each position from 2 on, compare the digit with the two before it and remember the largest digit that occurs three times in a row.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/largest_good_integer.h` | Interface, with who frees what |
| `src/largest_good_integer.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_largest_good_integer.c` | Tests |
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

* [v1-try-999-down-to-000](../v1-try-999-down-to-000/README.md): Try 999 down to 000 (`O(n)` time, `O(1)` space)
