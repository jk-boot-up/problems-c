# 389. Find the Difference — v1: Sort both texts

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-difference/)

## Problem

`t` is `s` shuffled with one extra letter added. Return that letter.

**Example**
```
s = "abcd", t = "abcde" → 'e',   s = "", t = "y" → 'y'
```

**Constraints**
* `0 <= s.length <= 1000`; `t.length == s.length + 1`

## Approach: Sort both texts

> The first difference in the sorted texts is the added letter.

**Comparison after sorting.** If all letters of `s` agree, the last letter of `t` is the new one.

* Time: **O(n log n)** — two sorts.
* Space: **O(n)** — two arrays.

## Project layout

| Path | Contents |
|------|----------|
| `src/find_the_difference.h` | Interface, with who frees what |
| `src/find_the_difference.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_find_the_difference.c` | Tests |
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

* [v2-count-the-letters](../v2-count-the-letters/README.md): Count the letters (`O(n)` time, `O(1)` space)
* [v3-xor-of-characters](../v3-xor-of-characters/README.md): XOR of characters (`O(n)` time, `O(1)` space)
