# 2696. Minimum String Length After Removing Substrings — v2: Stack

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-string-length-after-removing-substrings/)

## Problem

In one operation, remove any occurrence of `"AB"` or `"CD"` from the string; the rest is joined again. Return the smallest possible length.

**Example**
```
"ABFCACDB" → 2
"ACBBD"    → 5
```

**Constraints**
* up to `100` uppercase letters

## Approach: Stack

> A closing letter removes the fitting letter on top of the stack.

**Like brackets.** `A` and `B` behave like an opening and a closing bracket, and so do `C` and `D`. Put each letter on the stack, except if it forms a pair with the top: then remove the top. New pairs after joining are found automatically.

* Time: **O(n)** — each letter is pushed and popped at most once.
* Space: **O(n)** — the stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_length_after_removal.h` | Interface, with who frees what |
| `src/minimum_length_after_removal.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_minimum_length_after_removal.c` | Tests |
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

* [v1-replace-again-and-again](../v1-replace-again-and-again/README.md): Replace again and again (`O(n²)` time, `O(n)` space)
