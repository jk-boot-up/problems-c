# 165. Compare Version Numbers — v1: Split at the points

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/compare-version-numbers/)

## Problem

Compare two version strings made of revisions separated by dots. Revisions compare as integers (leading zeros ignored); a missing revision
counts as 0. Return `-1`, `0` or `1`.

**Example**
```
"1.2", "1.10" → -1,   "1.01", "1.001" → 0,   "1.0", "1.0.0.0" → 0
```

**Constraints**
* `1 <= length <= 500`; revisions fit in 32 bits.

## Approach: Split at the points

> Convert all parts to numbers and compare them in pairs.

**Lists of numbers.** `strtol` converts a part and also reports where the number ends; the next part starts behind the point there. Missing parts count as 0.

* Time: **O(m + n)** — splitting and comparing.
* Space: **O(m + n)** — the parts.

## Project layout

| Path | Contents |
|------|----------|
| `src/compare_version_numbers.h` | Interface, with who frees what |
| `src/compare_version_numbers.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_compare_version_numbers.c` | Tests |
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

* [v2-revision-wise-parsing](../v2-revision-wise-parsing/README.md): Revision-wise parsing (`O(m + n)` time, `O(1)` space)
