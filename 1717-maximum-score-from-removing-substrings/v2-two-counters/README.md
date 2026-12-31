# 1717. Maximum Score From Removing Substrings — v2: Two counters

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-score-from-removing-substrings/)

## Problem

Removing a substring `"ab"` gives `x` points, removing `"ba"` gives `y` points. Repeat as often as possible. Return the largest total.

**Example**
```
"cdbcbbaaabab", x = 4, y = 5   → 19
"aabbaaxybbaabb", x = 5, y = 4 → 20
```

**Constraints**
* `1 <= s.length <= 10^5`, `1 <= x, y <= 10^4`

## Approach: Two counters

> Remove the more valuable pair wherever possible, then the other one from what is left.

**Greedy.** Between other letters, the number of removable pairs is always `min(#a, #b)`, in any order. So get as many expensive pairs as possible. For the expensive pair `first second`: count waiting `first` letters; a `second` either completes a pair or stays. When the part ends, the letters left have the form `second…first…`; they form `min` cheap pairs.

* Time: **O(n)** — one pass.
* Space: **O(1)** — two counters.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_gain.h` | Interface, with who frees what |
| `src/maximum_gain.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_gain.c` | Tests |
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

* [v1-two-passes-with-a-stack](../v1-two-passes-with-a-stack/README.md): Two passes with a stack (`O(n)` time, `O(n)` space)
