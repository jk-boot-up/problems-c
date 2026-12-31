# 2269. Find the K-Beauty of a Number — v2: Cut windows with modulo

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-the-k-beauty-of-a-number/)

## Problem

Return how many substrings of length `k` of the number `num` are divisors of `num`. Leading zeros are allowed, 0 is not a divisor.

**Example**
```
num = 240, k = 2    → 2   (24, 40)
num = 430043, k = 2 → 2   (43 twice)
```

**Constraints**
* `1 <= num <= 10^9`, `1 <= k <= number of digits`

## Approach: Cut windows with modulo

> The last k digits are a remainder; dropping one digit gives the next window.

**No strings.** `rest % 10^k` is the window at the end of `rest`; `rest / 10` moves it to the left. The last window is reached when `rest` has only `k` digits, that is, below `10^k`.

* Time: **O(log num)** — one step per digit.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/k_beauty.h` | Interface, with who frees what |
| `src/k_beauty.c` | Solution |
| `tests/test_k_beauty.c` | Tests |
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

* [v1-cut-substrings](../v1-cut-substrings/README.md): Cut substrings (`O(k · log num)` time, `O(log num)` space)
