# 125. Valid Palindrome — v2: Two pointers

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/valid-palindrome/)

## Problem

A phrase is a **palindrome** if, after lower-casing it and removing every non-alphanumeric character, it reads the same
forward and backward. Return `true` if `s` is a palindrome.

**Example 1**
```
Input:  s = "A man, a plan, a canal: Panama"
Output: true
```

**Example 2**
```
Input:  s = "race a car"
Output: false
```

**Example 3**
```
Input:  s = " "
Output: true
```

**Constraints**
* `1 <= s.length <= 2 * 10^5`, printable ASCII.

## Approach: Two pointers

> Two pointers move inward, skipping non-alphanumerics and comparing letters case-insensitively.

**Two pointers.** `l` starts at 0 and `r` at the end. Skip characters that are not letters or digits. Compare
`toLowerCase(s[l])` with `toLowerCase(s[r])`; on mismatch return `false`; otherwise move both inward.

* Time: **O(n)** — each character is visited at most once.
* Space: **O(1)** — no cleaned copy of the string.

## Project layout

| Path | Contents |
|------|----------|
| `src/valid_palindrome.h` | Interface, with who frees what |
| `src/valid_palindrome.c` | Solution |
| `tests/test_valid_palindrome.c` | Tests |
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

* [v1-clean-and-reverse](../v1-clean-and-reverse/README.md): Clean and reverse (`O(n)` time, `O(n)` space)
