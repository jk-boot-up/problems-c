# 1405. Longest Happy String — v1: Heap of letters

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/longest-happy-string/)

## Problem

A string is **happy** if it uses only `'a'`, `'b'`, `'c'`, never contains `"aaa"`, `"bbb"` or `"ccc"`, and uses at most `a`, `b`, `c`
copies of each letter. Return any longest happy string (`""` if none).

**Example**
```
a = 1, b = 1, c = 7 → "ccaccbcc"  (length 8)
a = 7, b = 1, c = 0 → "aabaa"     (length 5)
```

**Constraints**
* `0 <= a, b, c <= 100`, `a + b + c > 0`

## Approach: Heap of letters

> Take the most frequent letter from a heap, or the second one if necessary.

**Greedy with a priority queue.** If the most frequent letter would be the third equal one in a row, use the next letter of the heap instead. This version also works for more than three letters.

* Time: **O(a + b + c)** — one letter per step; the heap has at most three entries.
* Space: **O(1)** — the heap, besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_happy_string.h` | Interface, with who frees what |
| `src/longest_happy_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_longest_happy_string.c` | Tests |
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

* [v2-greedy-by-remaining-count](../v2-greedy-by-remaining-count/README.md): Greedy by remaining count (`O(a + b + c)` time, `O(1)` space)
