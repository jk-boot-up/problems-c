# 3330. Find the Original Typed String I — v2: Count equal neighbours

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-original-typed-string-i/)

## Problem

While typing, at most one key was pressed too long, so that its character appears more often than intended. Return how many different texts may have been intended when `word` appeared.

**Example**
```
"abbcccc" → 5
"abcd"    → 1
"aaaa"    → 4
```

**Constraints**
* `1 <= word.length <= 100`

## Approach: Count equal neighbours

> Each character that repeats the one before it could be one too many.

**One group at a time.** Either everything is as intended: 1 text. Or one group of `L` equal characters was meant to be shorter: `L - 1` possibilities. The sum of all `L - 1` is the number of equal neighbours.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/possible_originals.h` | Interface, with who frees what |
| `src/possible_originals.c` | Solution |
| `tests/test_possible_originals.c` | Tests |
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

* [v1-generate-all-texts](../v1-generate-all-texts/README.md): Generate all texts (`O(n²)` time, `O(n²)` space)
