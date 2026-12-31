# 191. Number of 1 Bits — v1: Check all 32 bits

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-1-bits/)

## Problem

Return the number of set bits (`1`s) in the binary representation of a positive integer `n` (its Hamming weight).

**Example**
```
n = 11 (1011)            → 3
n = 128 (10000000)       → 1
n = 2147483645           → 30
```

**Constraints**
* `1 <= n <= 2^31 - 1`

## Approach: Check all 32 bits

> Test each of the 32 bits with a shift and a mask.

**Bit loop.** For `i = 0..31`, add `(n >>> i) & 1`.

* Time: **O(1)** — always 32 iterations.
* Space: **O(1)** — a counter.

## Project layout

| Path | Contents |
|------|----------|
| `src/number_of1_bits.h` | Interface, with who frees what |
| `src/number_of1_bits.c` | Solution |
| `tests/test_number_of1_bits.c` | Tests |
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

* [v2-clear-lowest-set-bit](../v2-clear-lowest-set-bit/README.md): Clear lowest set bit (`O(k)` time, `O(1)` space)
