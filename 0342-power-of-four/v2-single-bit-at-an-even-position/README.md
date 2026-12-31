# 342. Power of Four — v2: Single bit at an even position

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/power-of-four/)

## Problem

Return `true` if `n` is a power of four.

**Example**
```
16 → true
5  → false
1  → true
```

**Constraints**
* `-2^31 <= n <= 2^31 - 1`

## Approach: Single bit at an even position

> A power of four is a power of two whose single 1-bit sits at an even position.

**Two bit tests.** `n > 0 && (n & (n - 1)) == 0` checks for a single 1-bit. Powers of four have it at bit 0, 2, 4, …, so it must also
overlap the mask `0x55555555` (binary `…0101`).

* Time: **O(1)** — a few bit operations.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/power_of_four.h` | Interface, with who frees what |
| `src/power_of_four.c` | Solution |
| `tests/test_power_of_four.c` | Tests |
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

* [v1-divide-by-four](../v1-divide-by-four/README.md): Divide by four (`O(log n)` time, `O(1)` space)
