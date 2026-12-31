# 844. Backspace String Compare — v2: Backward two pointers

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/backspace-string-compare/)

## Problem

`#` is a backspace. Return `true` if `s` and `t` are equal after typing both into empty editors.

**Example**
```
"ab#c", "ad#c" → true,   "ab##", "c#d#" → true,   "a#c", "b" → false
```

**Constraints**
* `1 <= s.length, t.length <= 200`

**Follow-up:** O(n) time and O(1) space.

## Approach: Backward two pointers

> Walk both strings from the end, skipping characters erased by '#', and compare the survivors one by one.

**From the back.** For each string, find the next surviving character from the right by counting pending backspaces. Compare surviving
characters pairwise.

* Time: **O(m + n)** — each character once.
* Space: **O(1)** — a few indices.

## Project layout

| Path | Contents |
|------|----------|
| `src/backspace_string_compare.h` | Interface, with who frees what |
| `src/backspace_string_compare.c` | Solution |
| `tests/test_backspace_string_compare.c` | Tests |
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

* [v1-build-both-results](../v1-build-both-results/README.md): Build both results (`O(m + n)` time, `O(m + n)` space)
