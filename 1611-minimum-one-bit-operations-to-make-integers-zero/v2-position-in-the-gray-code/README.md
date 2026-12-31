# 1611. Minimum One Bit Operations to Make Integers Zero — v2: Position in the Gray code

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-one-bit-operations-to-make-integers-zero/)

## Problem

Two operations are allowed on the binary form of `n`: flip bit 0; or flip bit `i` if bit `i - 1` is 1 and all bits below it are 0. Return the fewest operations to reach 0.

**Example**
```
3 → 2   (11 → 01 → 00)
6 → 4   (110 → 010 → 011 → 001 → 000)
```

**Constraints**
* `0 <= n <= 10^9`

## Approach: Position in the Gray code

> The allowed operations are exactly the steps of the Gray code, so the answer is the index of n in it.

**Gray code.** In every state, at most two operations are possible: one goes forward in the Gray code sequence `0, 1, 3, 2, 6, 7, 5, 4, …`, one goes back. So the fewest steps from `n` to 0 are its index. The `i`-th Gray number is `i ^ (i >> 1)`; the inverse is the XOR of all right shifts of `n`.

* Time: **O(log n)** — one step per bit.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/one_bit_operations.h` | Interface, with who frees what |
| `src/one_bit_operations.c` | Solution |
| `tests/test_one_bit_operations.c` | Tests |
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

* [v1-recursion-over-the-highest-bit](../v1-recursion-over-the-highest-bit/README.md): Recursion over the highest bit (`O(log n)` time, `O(log n)` space)
