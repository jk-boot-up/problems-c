# 796. Rotate String — v2: KMP in the doubled string

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** String Matching &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/rotate-string/)

## Problem

A shift moves the first character of `s` to its end. Return `true` if `s` can become `goal` after some number of shifts.

**Example**
```
s = "abcde", goal = "cdeab" → true
s = "abcde", goal = "abced" → false
```

**Constraints**
* `1 <= s.length, goal.length <= 100`

## Approach: KMP in the doubled string

> Every rotation of s is a substring of s + s.

**Search s + s.** If the lengths match, `goal` is a rotation exactly if it occurs in `s + s`. KMP finds it without going back in the text: the failure table tells how much of the pattern is still matched after a mismatch.

* Time: **O(n)** — table and search are linear.
* Space: **O(n)** — the failure table.

## Project layout

| Path | Contents |
|------|----------|
| `src/rotate_string.h` | Interface, with who frees what |
| `src/rotate_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_rotate_string.c` | Tests |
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

* [v1-try-every-shift](../v1-try-every-shift/README.md): Try every shift (`O(n²)` time, `O(1)` space)
