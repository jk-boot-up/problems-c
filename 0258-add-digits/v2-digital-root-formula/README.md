# 258. Add Digits — v2: Digital root formula

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/add-digits/)

## Problem

Given a non-negative integer `num`, repeatedly add its digits until one digit remains, and return it.

**Example**
```
38 → 3 + 8 = 11 → 1 + 1 = 2
0  → 0
```

**Constraints**
* `0 <= num <= 2^31 - 1`

## Approach: Digital root formula

> A number and its digit sum leave the same remainder mod 9, so the answer is the digital root.

**Mod 9.** Since `10 ≡ 1 (mod 9)`, a number and its digit sum are congruent mod 9, and so is the final digit. That digit is between 1 and
9 for positive input, so it equals `1 + (num - 1) % 9`. Zero stays zero.

* Time: **O(1)** — one division with remainder.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/add_digits.h` | Interface, with who frees what |
| `src/add_digits.c` | Solution |
| `tests/test_add_digits.c` | Tests |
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

* [v1-repeated-digit-sums](../v1-repeated-digit-sums/README.md): Repeated digit sums (`O(log n)` time, `O(1)` space)
