# 1092. Shortest Common Supersequence — v1: Store the strings themselves

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/shortest-common-supersequence/)

## Problem

Return a shortest string that has both `str1` and `str2` as subsequences. Any one is accepted.

**Example**
```
"abac", "cab"          → "cabac"
"aaaaaaaa", "aaaaaaaa" → "aaaaaaaa"
```

**Constraints**
* up to `1000` letters each

## Approach: Store the strings themselves

> Keep the shortest supersequence of every pair of prefixes.

**DP on strings.** For equal last letters, append it to the result of both shorter prefixes. Otherwise, append one of the two last letters to the shorter candidate. No way back is needed, but every step copies a string.

* Time: **O(n · m · (n + m))** — copying strings.
* Space: **O(m · (n + m))** — one row of strings.

## Project layout

| Path | Contents |
|------|----------|
| `src/shortest_supersequence.h` | Interface, with who frees what |
| `src/shortest_supersequence.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_shortest_supersequence.c` | Tests |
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

* [v2-common-letters-once](../v2-common-letters-once/README.md): Common letters once (`O(n · m)` time, `O(n · m)` space)
