# 1903. Largest Odd Number in String — v1: Test all substrings

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/largest-odd-number-in-string/)

## Problem

Return the largest odd number that is a non-empty substring of `num`, or `""` if there is none.

**Example**
```
"52"    → "5"
"4206"  → ""
"35427" → "35427"
```

**Constraints**
* `1 <= num.length <= 10^5`, no leading zeros

## Approach: Test all substrings

> Go through every substring and keep the largest odd one.

**Brute force.** Compare numbers as texts: first by length, then by digits. Substrings with a leading zero are skipped; they never win.

* Time: **O(n³)** — `n²` substrings, copied and compared.
* Space: **O(n)** — the best substring.

## Project layout

| Path | Contents |
|------|----------|
| `src/largest_odd_number.h` | Interface, with who frees what |
| `src/largest_odd_number.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_largest_odd_number.c` | Tests |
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

* [v2-last-odd-digit](../v2-last-odd-digit/README.md): Last odd digit (`O(n)` time, `O(1)` space)
