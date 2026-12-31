# 1415. The k-th Lexicographical String of All Happy Strings of Length n — v1: Build them in order

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/the-k-th-lexicographical-string-of-all-happy-strings-of-length-n/)

## Problem

A happy string consists only of `a`, `b`, `c` and never has two equal neighbours. Return the `k`-th one of length `n` in lexicographic order, or `""` if there are fewer.

**Example**
```
n = 1, k = 3 → "c"
n = 1, k = 4 → ""
n = 3, k = 9 → "cab"
```

**Constraints**
* `1 <= n <= 10`, `1 <= k <= 100`

## Approach: Build them in order

> Create the strings in lexicographic order and count down.

**Backtracking.** Trying `a`, `b`, `c` in this order produces the strings sorted. Stop at the `k`-th complete one.

* Time: **O(n · 2^n)** — at most all happy strings.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/happy_string.h` | Interface, with who frees what |
| `src/happy_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_happy_string.c` | Tests |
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

* [v2-compute-each-letter](../v2-compute-each-letter/README.md): Compute each letter (`O(n)` time, `O(1)` space)
