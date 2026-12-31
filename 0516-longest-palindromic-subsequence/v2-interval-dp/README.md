# 516. Longest Palindromic Subsequence — v2: Interval DP

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/longest-palindromic-subsequence/)

## Problem

Return the length of the longest **palindromic subsequence** of `s`.

**Example**
```
"bbbab" → 4 ("bbbb"),   "cbbd" → 2 ("bb")
```

**Constraints**
* `1 <= s.length <= 1000`

## Approach: Interval DP

> Matching ends add 2 to the inner answer; otherwise drop one end.

**Interval DP.** `dp[i][j]` for `s[i..j]`: `dp[i][i] = 1`; equal ends give `dp[i+1][j-1] + 2`; otherwise `max(dp[i+1][j], dp[i][j-1])`.
Fill `i` from right to left.

* Time: **O(n²)** — each interval once.
* Space: **O(n²)** — the table.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_palindromic_subsequence.h` | Interface, with who frees what |
| `src/longest_palindromic_subsequence.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_palindromic_subsequence.c` | Tests |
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

* [v1-recursion-from-both-ends](../v1-recursion-from-both-ends/README.md): Recursion from both ends (`O(2ⁿ)` time, `O(n)` space)
