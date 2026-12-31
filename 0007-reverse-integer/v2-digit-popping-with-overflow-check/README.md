# 7. Reverse Integer — v2: Digit popping with overflow check

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reverse-integer/)

## Problem

Reverse the digits of a signed 32-bit integer `x`. If the result overflows the 32-bit range, return 0. Assume no 64-bit integers are
available.

**Example**
```
123 → 321,   -123 → -321,   120 → 21,   1534236469 → 0
```

**Constraints**
* `-2^31 <= x <= 2^31 - 1`

## Approach: Digit popping with overflow check

> Pop digits from the end and push them onto the result, checking for 32-bit overflow before each push.

**Check before multiplying.** `rev * 10 + d` overflows exactly when `rev > MAX/10` (or equals it with `d > 7`), and symmetrically for the
minimum. In C, `%` keeps the sign, so negative numbers work digit by digit.

* Time: **O(log x)** — one step per digit.
* Space: **O(1)** — one int.

## Project layout

| Path | Contents |
|------|----------|
| `src/reverse_integer.h` | Interface, with who frees what |
| `src/reverse_integer.c` | Solution |
| `tests/test_reverse_integer.c` | Tests |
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

* [v1-reverse-the-text](../v1-reverse-the-text/README.md): Reverse the text (`O(log x)` time, `O(log x)` space)
