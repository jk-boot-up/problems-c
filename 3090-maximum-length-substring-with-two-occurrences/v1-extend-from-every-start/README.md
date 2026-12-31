# 3090. Maximum Length Substring With Two Occurrences — v1: Extend from every start

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-length-substring-with-two-occurrences/)

## Problem

Return the length of the longest substring in which each letter occurs at most twice.

**Example**
```
"bcbbbcba" → 4   ("bcba")
"aaaa"     → 2
```

**Constraints**
* `2 <= s.length <= 100`, lowercase letters

## Approach: Extend from every start

> Start at each index and stop at the first letter that occurs a third time.

**Brute force.** Fresh counters for each start.

* Time: **O(n²)** — formally; since a window has at most 52 letters, each start stops early.
* Space: **O(1)** — 26 counters.

## Project layout

| Path | Contents |
|------|----------|
| `src/max_length_two_occurrences.h` | Interface, with who frees what |
| `src/max_length_two_occurrences.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_max_length_two_occurrences.c` | Tests |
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

* [v2-shrink-when-a-letter-occurs-three-times](../v2-shrink-when-a-letter-occurs-three-times/README.md): Shrink when a letter occurs three times (`O(n)` time, `O(1)` space)
