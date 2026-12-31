# 650. 2 Keys Keyboard — v2: Sum of prime factors

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/2-keys-keyboard/)

## Problem

The screen starts with one `'A'`. Each step is either **Copy All** (copy everything on screen) or **Paste** (append the last copy). Return
the minimum number of steps to get exactly `n` letters.

**Example**
```
n = 3 → 3   (copy, paste, paste)
n = 1 → 0
n = 6 → 5   (copy, paste → 2; copy, paste, paste → 6)
```

**Constraints**
* `1 <= n <= 1000`

## Approach: Sum of prime factors

> Copying d letters and pasting them d − 1 more times multiplies the count by d at a cost of d, so the answer is the sum of the prime factors.

**Factorisation.** A copy followed by `d - 1` pastes multiplies the length by `d` and costs `d` steps. So any plan is a factorisation
`n = d₁ · d₂ · …` with cost `d₁ + d₂ + …`. Splitting a composite `d = a · b` never costs more (`a + b <= a · b`), so the minimum is the
sum of the prime factors (with multiplicity).

* Time: **O(√n)** — trial division.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/two_keys_keyboard.h` | Interface, with who frees what |
| `src/two_keys_keyboard.c` | Solution |
| `tests/test_two_keys_keyboard.c` | Tests |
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

* [v1-dynamic-programming-over-divisors](../v1-dynamic-programming-over-divisors/README.md): Dynamic programming over divisors (`O(n²)` time, `O(n)` space)
