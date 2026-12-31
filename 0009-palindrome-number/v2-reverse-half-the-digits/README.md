# 9. Palindrome Number — v2: Reverse half the digits

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/palindrome-number/)

## Problem

Return `true` if the integer `x` reads the same forward and backward.

**Example**
```
121 → true,   -121 → false (reads 121-),   10 → false
```

**Constraints**
* `-2^31 <= x <= 2^31 - 1`

**Follow-up:** solve it without converting to a string.

## Approach: Reverse half the digits

> Reverse only the lower half of the digits and compare it with the upper half; no overflow, no strings.

**Half reversal.** Negative numbers and numbers ending in 0 (except 0) are not palindromes. Pop digits from `x` onto `rev` while
`x > rev`. Then `x == rev` (even length) or `x == rev / 10` (odd length, the middle digit sits in `rev`).

* Time: **O(log n)** — half of the digits are processed.
* Space: **O(1)** — two ints.

## Project layout

| Path | Contents |
|------|----------|
| `src/palindrome_number.h` | Interface, with who frees what |
| `src/palindrome_number.c` | Solution |
| `tests/test_palindrome_number.c` | Tests |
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

* [v1-compare-as-a-string](../v1-compare-as-a-string/README.md): Compare as a string (`O(log n)` time, `O(log n)` space)
