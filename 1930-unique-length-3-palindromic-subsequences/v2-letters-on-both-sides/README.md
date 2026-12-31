# 1930. Unique Length-3 Palindromic Subsequences — v2: Letters on both sides

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/unique-length-3-palindromic-subsequences/)

## Problem

Return how many different palindromes of length 3 are subsequences of `s`.

**Example**
```
"aabca"   → 3   (aba, aaa, aca)
"adc"     → 0
"bbcbaba" → 4
```

**Constraints**
* `3 <= s.length <= 10^5`, lowercase letters

## Approach: Letters on both sides

> For each middle position, every letter that occurs both left and right gives a palindrome.

**Sets as bits.** `left` holds the letters before the middle, `right` those after it. Counters tell when a letter disappears from the right side. For the middle letter `c`, all letters of `left & right` can be the outer ones; collect them in `outer[c]`, so that repeated palindromes count once.

* Time: **O(n)** — constant work per position.
* Space: **O(1)** — 26 counters and masks.

## Project layout

| Path | Contents |
|------|----------|
| `src/palindromic_subsequences.h` | Interface, with who frees what |
| `src/palindromic_subsequences.c` | Solution |
| `tests/test_palindromic_subsequences.c` | Tests |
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

* [v1-first-and-last-occurrence](../v1-first-and-last-occurrence/README.md): First and last occurrence (`O(26 · n)` time, `O(1)` space)
