# 87. Scramble String — v1: Memoized recursion with pruning

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/scramble-string/)

## Problem

A string is scrambled by splitting it into two non-empty parts, optionally swapping them, and scrambling each part recursively. Return
`true` if `s2` is a scrambled string of `s1`.

**Example**
```
"great", "rgeat" → true,   "abcde", "caebd" → false,   "a", "a" → true
```

**Constraints**
* `1 <= s1.length <= 30`; `s2.length == s1.length`

## Approach: Memoized recursion with pruning

> s2 is a scramble of s1 if some split of s1 matches s2's halves either in order or swapped, recursively.

**Recursion + memo.** `scr(a, b)`: equal strings are true; different letter counts are false. Otherwise try every split length `k`:
(`a[..k]` ~ `b[..k]` and `a[k..]` ~ `b[k..]`) or (`a[..k]` ~ `b[n-k..]` and `a[k..]` ~ `b[..n-k]`). The parts are given by their starts and their length, so nothing is copied, and the results are kept in a table for these three numbers.

* Time: **O(n⁴)** — O(n³) distinct substring pairs, each trying O(n) splits.
* Space: **O(n³)** — the memo.

## Project layout

| Path | Contents |
|------|----------|
| `src/scramble_string.h` | Interface, with who frees what |
| `src/scramble_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_scramble_string.c` | Tests |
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

* [v2-table-by-length](../v2-table-by-length/README.md): Table by length (`O(n⁴)` time, `O(n³)` space)
