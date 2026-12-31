# 3019. Number of Changing Keys — v1: Convert to lower case

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** String &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-changing-keys/)

## Problem

A user typed the letters of `s`. Return how often the key changed; upper and lower case of the same letter use the same key.

**Example**
```
"aAbBcC"   → 2
"AaAaAaaA" → 0
```

**Constraints**
* `1 <= s.length <= 100`

## Approach: Convert to lower case

> Convert first, then compare neighbouring letters.

**Library function.** `tolower` is easy to read and independent of bit patterns.

* Time: **O(n)** — conversion and one pass.
* Space: **O(n)** — the converted string.

## Project layout

| Path | Contents |
|------|----------|
| `src/changing_keys.h` | Interface, with who frees what |
| `src/changing_keys.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_changing_keys.c` | Tests |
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

* [v2-ignore-the-case-bit](../v2-ignore-the-case-bit/README.md): Ignore the case bit (`O(n)` time, `O(1)` space)
