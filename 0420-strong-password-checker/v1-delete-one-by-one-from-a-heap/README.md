# 420. Strong Password Checker — v1: Delete one by one from a heap

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/strong-password-checker/)

## Problem

A strong password has 6 to 20 characters, at least one lower-case letter, one upper-case letter and one digit, and no three equal characters in a row. One step inserts, deletes or replaces a character. Return the fewest steps that make `password` strong.

**Example**
```
"a"        → 5
"aA1"      → 3
"1337C0d3" → 0
```

**Constraints**
* `1 <= password.length <= 50`

## Approach: Delete one by one from a heap

> Give each forced deletion to the run where it brings the next saving soonest.

**Priority queue.** The runs are ordered by `length % 3`: at remainder 0, a single deletion saves a replacement. Each forced deletion shortens the best run by one and puts it back. Afterwards the remaining runs need `length / 3` replacements each.

* Time: **O(n log n)** — up to `n` deletions, each a heap operation.
* Space: **O(n)** — the runs.

## Project layout

| Path | Contents |
|------|----------|
| `src/strong_password.h` | Interface, with who frees what |
| `src/strong_password.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_strong_password.c` | Tests |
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

* [v2-combine-the-three-rules](../v2-combine-the-three-rules/README.md): Combine the three rules (`O(n)` time, `O(n)` space)
