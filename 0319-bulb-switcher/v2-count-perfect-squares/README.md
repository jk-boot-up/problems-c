# 319. Bulb Switcher — v2: Count perfect squares

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/bulb-switcher/)

## Problem

There are `n` bulbs, all off. In round `i` (for `i = 1..n`) you toggle every `i`-th bulb. Return how many bulbs are on after `n` rounds.

**Example**
```
n = 3 → 1
n = 0 → 0
n = 1 → 1
```

**Constraints**
* `0 <= n <= 10^9`

## Approach: Count perfect squares

> Bulb i is toggled once per divisor; only perfect squares have an odd number of divisors.

**Divisors pair up.** Bulb `k` is toggled in every round `d` that divides `k`. Divisors come in pairs `d` and `k / d`, except when
`d = √k`. So bulb `k` ends on exactly when `k` is a perfect square, and there are `⌊√n⌋` of those up to `n`.

* Time: **O(1)** — one square root.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/bulb_switcher.h` | Interface, with who frees what |
| `src/bulb_switcher.c` | Solution |
| `tests/test_bulb_switcher.c` | Tests |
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

* [v1-count-the-squares-one-by-one](../v1-count-the-squares-one-by-one/README.md): Count the squares one by one (`O(√n)` time, `O(1)` space)
