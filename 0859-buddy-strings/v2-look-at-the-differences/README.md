# 859. Buddy Strings — v2: Look at the differences

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/buddy-strings/)

## Problem

Return whether swapping exactly two letters (at different indices) of `s` gives `goal`.

**Example**
```
"ab", "ba" → true
"ab", "ab" → false
"aa", "aa" → true
```

**Constraints**
* up to `2 * 10^4` lowercase letters

## Approach: Look at the differences

> Either exactly two places differ crosswise, or the strings are equal and some letter occurs twice.

**Two cases.** Equal strings: the swap must not change anything, so two equal letters are needed. Otherwise: remember the first differing index; at the second one, the letters must be crossed; there must be no third.

* Time: **O(n)** — one pass.
* Space: **O(1)** — 26 marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/buddy_strings.h` | Interface, with who frees what |
| `src/buddy_strings.c` | Solution |
| `tests/test_buddy_strings.c` | Tests |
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

* [v1-try-every-swap](../v1-try-every-swap/README.md): Try every swap (`O(n³)` time, `O(n)` space)
