# 166. Fraction to Recurring Decimal — v2: Long division with a remainder map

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

## Approach: Long division with a remainder map

> Long division repeats exactly when a remainder repeats; remember where each remainder first appeared.

**Long division.** Work with `long long` absolute values (so `-2^31` does not overflow) and add the sign first. After the integer part, keep
multiplying the remainder by 10 to produce the next digit. Store each remainder with the position of the digit it produces. When a
remainder comes back, the digits from that position onward repeat forever: insert `(` there and close with `)`.

* Time: **O(d)** — `d` is the denominator; there are fewer than `d` distinct remainders.
* Space: **O(d)** — the remainder map.

## Project layout

| Path | Contents |
|------|----------|
| `src/fraction_to_decimal.h` | Interface, with who frees what |
| `src/fraction_to_decimal.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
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

* [v1-search-repeated-remainders-in-a-list](../v1-search-repeated-remainders-in-a-list/README.md): Search repeated remainders in a list (`O(d²)` time, `O(d)` space)
