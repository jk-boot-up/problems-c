# 1163. Last Substring in Lexicographical Order — v2: Compare two candidates

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/last-substring-in-lexicographical-order/)

## Problem

Return the substring of `s` that comes last in alphabetical order.

**Example**
```
"abab"     → "bab"
"leetcode" → "tcode"
```

**Constraints**
* `1 <= s.length <= 4 * 10^5`

## Approach: Compare two candidates

> Keep the best start and a challenger; when they differ, whole blocks of starts can be skipped.

**The answer is a suffix.** Extending a substring makes it larger, so only the start matters. Compare the suffixes at `best` and `next` letter by letter; they agree for `same` letters. If `best` has the larger letter, no start within `next … next + same` can win, so `next` jumps behind them. If `next` has the larger one, no start within `best … best + same` can win.

* Time: **O(n)** — every comparison moves one of the starts forward.
* Space: **O(1)** — besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/last_substring.h` | Interface, with who frees what |
| `src/last_substring.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_last_substring.c` | Tests |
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

* [v1-compare-all-suffixes](../v1-compare-all-suffixes/README.md): Compare all suffixes (`O(n²)` time, `O(1)` space)
