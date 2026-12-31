# 2904. Shortest and Lexicographically Smallest Beautiful String — v2: Window from one to one

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/shortest-and-lexicographically-smallest-beautiful-string/)

## Problem

A substring of the binary string `s` is beautiful if it contains exactly `k` ones. Return the shortest beautiful substring; among several, the lexicographically smallest one; `""` if there is none.

**Example**
```
"100011001", k = 3 → "11001"
"1011", k = 2      → "11"
"000", k = 1       → ""
```

**Constraints**
* `1 <= s.length <= 100`

## Approach: Window from one to one

> A shortest substring begins and ends with a 1, so for each end there is only one candidate.

**Shrink as far as possible.** Add a character on the right. While there are more than `k` ones or the window begins with 0, remove on the left. If it has exactly `k` ones, compare it with the best: first by length, then alphabetically.

* Time: **O(n²)** — `n` windows, each compared or copied in O(n).
* Space: **O(n)** — the best substring.

## Project layout

| Path | Contents |
|------|----------|
| `src/shortest_beautiful_substring.h` | Interface, with who frees what |
| `src/shortest_beautiful_substring.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_shortest_beautiful_substring.c` | Tests |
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

* [v1-all-substrings-by-length](../v1-all-substrings-by-length/README.md): All substrings by length (`O(n³)` time, `O(n)` space)
