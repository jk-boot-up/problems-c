# 461. Hamming Distance — v2: XOR and count bits

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/hamming-distance/)

## Problem

Return the number of bit positions where `x` and `y` differ.

**Example**
```
x = 1, y = 4 → 2   (0001 vs 0100)
x = 3, y = 1 → 1
```

**Constraints**
* `0 <= x, y <= 2^31 - 1`

## Approach: XOR and count bits

> XOR leaves 1s exactly where the bits differ; count them.

**Kernighan's trick.** `z = x ^ y` has a 1 at each differing position. `z &= z - 1` clears the lowest 1-bit; count how many times until
`z` is 0.

* Time: **O(1)** — at most 31 iterations.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/hamming_distance.h` | Interface, with who frees what |
| `src/hamming_distance.c` | Solution |
| `tests/test_hamming_distance.c` | Tests |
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

* [v1-compare-the-last-bits](../v1-compare-the-last-bits/README.md): Compare the last bits (`O(1)` time, `O(1)` space)
