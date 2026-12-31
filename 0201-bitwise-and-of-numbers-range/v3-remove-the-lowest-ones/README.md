# 201. Bitwise AND of Numbers Range — v3: Remove the lowest ones

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/bitwise-and-of-numbers-range/)

## Problem

Return the bitwise AND of all integers in the inclusive range `[left, right]`.

**Example**
```
[5, 7] → 4,   [0, 0] → 0,   [1, 2147483647] → 0
```

**Constraints**
* `0 <= left <= right <= 2^31 - 1`

## Approach: Remove the lowest ones

> Clear the last 1 of the right number until it is not larger than the left one.

**Skip many numbers at once.** `right & (right - 1)` removes the lowest 1. This number still lies in the range as long as it is not below `left`, so its missing bits are 0 in the result anyway. What is left is the common beginning.

* Time: **O(1)** — at most 31 steps, one per 1 of `right`.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/range_bitwise_and.h` | Interface, with who frees what |
| `src/range_bitwise_and.c` | Solution |
| `tests/test_range_bitwise_and.c` | Tests |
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

* [v1-combine-all-numbers](../v1-combine-all-numbers/README.md): Combine all numbers (`O(n)` time, `O(1)` space)
* [v2-common-prefix-by-shifting](../v2-common-prefix-by-shifting/README.md): Common prefix by shifting (`O(1)` time, `O(1)` space)
