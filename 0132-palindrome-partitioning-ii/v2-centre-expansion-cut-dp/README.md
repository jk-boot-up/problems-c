# 132. Palindrome Partitioning II — v2: Centre expansion + cut DP

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Multidimensional DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/palindrome-partitioning-ii/)

## Problem

Return the minimum number of cuts needed to partition `s` so that every piece is a palindrome.

**Example**
```
"aab" → 1 ("aa" | "b"),   "a" → 0,   "ab" → 1
```

**Constraints**
* `1 <= s.length <= 2000`

## Approach: Centre expansion + cut DP

> Expand around every centre; each palindrome s[l..r] offers cuts[r + 1] = cuts[l] + 1.

**DP on prefix lengths.** `cuts[i]` = minimum pieces for `s[0..i)` minus 1 (`cuts[0] = -1`). For each centre, expand outward; every palindrome
`s[l..r]` gives `cuts[r+1] = min(cuts[r+1], cuts[l] + 1)`.

* Time: **O(n²)** — every palindrome is enumerated once from its centre.
* Space: **O(n)** — the cuts array.

## Project layout

| Path | Contents |
|------|----------|
| `src/palindrome_partitioning_ii.h` | Interface, with who frees what |
| `src/palindrome_partitioning_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_palindrome_partitioning_ii.c` | Tests |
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

* [v1-recursion-over-the-first-part](../v1-recursion-over-the-first-part/README.md): Recursion over the first part (`O(n · 2ⁿ)` time, `O(n)` space)
