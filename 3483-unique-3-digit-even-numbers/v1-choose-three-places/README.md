# 3483. Unique 3-Digit Even Numbers — v1: Choose three places

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Enumeration &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/unique-3-digit-even-numbers/)

## Problem

Return how many different even three-digit numbers can be formed from the given digits. Each digit can be used as often as it occurs; no leading zero.

**Example**
```
[1,2,3,4] → 12
[0,2,2]   → 2   (202, 220)
[6,6,6]   → 1
```

**Constraints**
* `3` to `10` digits

## Approach: Choose three places

> Form all numbers with three nested loops and collect them in a set.

**Set against duplicates.** Three different indices give the digits. If a digit occurs twice, the same number is formed several times, so a set is needed.

* Time: **O(n³)** — all ordered triples.
* Space: **O(1)** — at most 450 numbers in the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/three_digit_even.h` | Interface, with who frees what |
| `src/three_digit_even.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_three_digit_even.c` | Tests |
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

* [v2-test-all-even-numbers](../v2-test-all-even-numbers/README.md): Test all even numbers (`O(1)` time, `O(1)` space)
