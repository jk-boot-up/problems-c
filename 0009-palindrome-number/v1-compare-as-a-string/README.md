# 9. Palindrome Number — v1: Compare as a string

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

## Approach: Compare as a string

> Convert to a string and compare characters from both ends.

**String two pointers.** Write `x` into a string with `snprintf`, then compare `s[i]` with `s[n-1-i]`.

* Time: **O(log n)** — the string has about log₁₀ n characters.
* Space: **O(log n)** — the string.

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

* [v2-reverse-half-the-digits](../v2-reverse-half-the-digits/README.md): Reverse half the digits (`O(log n)` time, `O(1)` space)
