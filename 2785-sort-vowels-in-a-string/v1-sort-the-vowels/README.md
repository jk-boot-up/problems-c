# 2785. Sort Vowels in a String — v1: Sort the vowels

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sort-vowels-in-a-string/)

## Problem

Consonants keep their places. The vowels (`a e i o u`, in lower and upper case) are rearranged by ascending ASCII value; capitals come first. Return the new string.

**Example**
```
"lEetcOde" → "lEOtcede"
"lYmpH"    → "lYmpH"
```

**Constraints**
* `1 <= s.length <= 10^5`, only letters

## Approach: Sort the vowels

> Take out all vowels, sort them, and put them back.

**Library sort.** Sorting characters uses their ASCII values, so capitals come first automatically.

* Time: **O(n log n)** — sorting the vowels.
* Space: **O(n)** — vowels and the new string.

## Project layout

| Path | Contents |
|------|----------|
| `src/sort_vowels.h` | Interface, with who frees what |
| `src/sort_vowels.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_sort_vowels.c` | Tests |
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

* [v2-counting-sort](../v2-counting-sort/README.md): Counting sort (`O(n)` time, `O(n)` space)
