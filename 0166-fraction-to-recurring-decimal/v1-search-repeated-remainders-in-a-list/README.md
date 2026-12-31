# 166. Fraction to Recurring Decimal — v1: Search repeated remainders in a list

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/fraction-to-recurring-decimal/)

## Problem

Given two integers `numerator` and `denominator`, return the fraction as a string. If the fractional part repeats, wrap the repeating
part in parentheses.

**Example**
```
1 / 2    → "0.5"
2 / 1    → "2"
4 / 333  → "0.(012)"
1 / 6    → "0.1(6)"
-50 / 8  → "-6.25"
```

**Constraints**
* `-2^31 <= numerator, denominator <= 2^31 - 1`, `denominator != 0`

## Approach: Search repeated remainders in a list

> Store all remainders in order and compare each new one with them.

**Without a map.** The division repeats as soon as a remainder occurs again. The index of the first occurrence is the place of the opening bracket. The search in the list takes longer with every digit.

* Time: **O(d²)** — `d` digits before the repetition, up to the size of the denominator.
* Space: **O(d)** — remainders and digits.

## Project layout

| Path | Contents |
|------|----------|
| `src/fraction_to_decimal.h` | Interface, with who frees what |
| `src/fraction_to_decimal.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_fraction_to_decimal.c` | Tests |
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

* [v2-long-division-with-a-remainder-map](../v2-long-division-with-a-remainder-map/README.md): Long division with a remainder map (`O(d)` time, `O(d)` space)
