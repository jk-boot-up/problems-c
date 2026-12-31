# 1358. Number of Substrings Containing All Three Characters — v2: Last position of each letter

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-substrings-containing-all-three-characters/)

## Problem

`s` consists of `a`, `b` and `c`. Return how many substrings contain each of the three letters at least once.

**Example**
```
"abcabc" → 10
"aaacb"  → 3
"abc"    → 1
```

**Constraints**
* `3 <= s.length <= 5 * 10^4`

## Approach: Last position of each letter

> For each end, every start up to the smallest last position gives a valid substring.

**Count by the right end.** Remember where `a`, `b` and `c` were seen last. A substring ending at `i` contains all three exactly if it starts at or before the smallest of these positions, so there are `min + 1` of them (0 while a letter is missing).

* Time: **O(n)** — constant work per letter.
* Space: **O(1)** — three positions.

## Project layout

| Path | Contents |
|------|----------|
| `src/substrings_with_all_three.h` | Interface, with who frees what |
| `src/substrings_with_all_three.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_substrings_with_all_three.c` | Tests |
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

* [v1-extend-from-every-start](../v1-extend-from-every-start/README.md): Extend from every start (`O(n²)` time, `O(1)` space)
