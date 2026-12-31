# 767. Reorganize String — v1: Heap of letters

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reorganize-string/)

## Problem

Rearrange `s` so that no two adjacent characters are equal. Return any valid arrangement, or `""` if none exists.

**Example**
```
"aab"  → "aba"
"aaab" → ""
```

**Constraints**
* `1 <= s.length <= 500`, lower-case letters

## Approach: Heap of letters

> Always take the most frequent letter that differs from the last one.

**Greedy.** The letter with the most remaining copies is the most urgent. After it was used, it waits for one round and returns to the heap afterwards. If the heap is empty while copies are still waiting, no order exists.

* Time: **O(n log 26)** — one heap operation per letter.
* Space: **O(1)** — at most 26 letters, besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/reorganize_string.h` | Interface, with who frees what |
| `src/reorganize_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_reorganize_string.c` | Tests |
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

* [v2-fill-even-slots-then-odd](../v2-fill-even-slots-then-odd/README.md): Fill even slots, then odd (`O(n)` time, `O(n)` space)
