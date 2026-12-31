# 1647. Minimum Deletions to Make Character Frequencies Unique — v1: Set of used frequencies

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-deletions-to-make-character-frequencies-unique/)

## Problem

Delete as few characters as possible so that no two different letters have the same frequency. Return the number of deletions.

**Example**
```
"aab"      → 0
"aaabbbcc" → 2
"ceabaacb" → 2
```

**Constraints**
* `1 <= s.length <= 10^5`, lowercase letters

## Approach: Set of used frequencies

> Lower each frequency until it is unused.

**No sorting.** Take the letters in any order. While the frequency is already taken, delete one more character. The order does not change the total number of deletions.

* Time: **O(n)** — at most `n` deletions in total.
* Space: **O(1)** — at most 26 values in the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/unique_frequencies.h` | Interface, with who frees what |
| `src/unique_frequencies.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_unique_frequencies.c` | Tests |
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

* [v2-sorted-frequencies-with-a-limit](../v2-sorted-frequencies-with-a-limit/README.md): Sorted frequencies with a limit (`O(n)` time, `O(1)` space)
