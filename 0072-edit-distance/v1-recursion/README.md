# 72. Edit Distance — v1: Recursion

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/edit-distance/)

## Problem

Return the minimum number of operations (insert a character, delete a character, replace a character) to convert `word1` into `word2`.

**Example**
```
horse → ros:  3  (replace h→r, delete r, delete e)
intention → execution:  5
```

**Constraints**
* `0 <= word1.length, word2.length <= 500`; lowercase letters.

## Approach: Recursion

> Compare the last characters and try all three operations if they differ.

**Direct translation.** If the last characters are equal, both words get shorter for free. Otherwise, take the cheapest of deleting, inserting and replacing, plus 1. The same pairs of prefixes are solved again and again.

* Time: **O(3^(m+n))** — three calls for each pair of different characters.
* Space: **O(m + n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/edit_distance.h` | Interface, with who frees what |
| `src/edit_distance.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_edit_distance.c` | Tests |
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

* [v2-2d-dp-table](../v2-2d-dp-table/README.md): 2D DP table (`O(m·n)` time, `O(m·n)` space)
