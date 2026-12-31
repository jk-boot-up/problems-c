# 3445. Maximum Difference Between Even and Odd Frequency II — v1: Count every substring

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-difference-between-even-and-odd-frequency-ii/)

## Problem

`s` consists of the digits 0 to 4. In a substring of length at least `k`, let `a` be a character with an odd frequency and `b` one with an even frequency greater than 0. Return the largest `freq[a] - freq[b]`.

**Example**
```
"12233", k = 4   → -1
"1122211", k = 3 → 1
"110", k = 3     → -1
```

**Constraints**
* up to `3 * 10^4` characters

## Approach: Count every substring

> Extend from each start and look at the five counts.

**Brute force.** In a fixed substring, the best choice is the largest odd count and the smallest even count above 0.

* Time: **O(5 · n²)** — five counts for each substring.
* Space: **O(1)** — five counters.

## Project layout

| Path | Contents |
|------|----------|
| `src/frequency_difference.h` | Interface, with who frees what |
| `src/frequency_difference.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_frequency_difference.c` | Tests |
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

* [v2-best-prefix-per-parity](../v2-best-prefix-per-parity/README.md): Best prefix per parity (`O(20 · n)` time, `O(1)` space)
