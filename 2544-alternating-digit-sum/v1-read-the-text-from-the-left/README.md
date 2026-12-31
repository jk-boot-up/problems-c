# 2544. Alternating Digit Sum — v1: Read the text from the left

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Math &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/alternating-digit-sum/)

## Problem

The first (most significant) digit of `n` is positive, and the signs of the following digits alternate. Return the sum of all digits with their signs.

**Example**
```
521    → 4   (5 − 2 + 1)
111    → 1
886996 → 0
```

**Constraints**
* `1 <= n <= 10^9`

## Approach: Read the text from the left

> Convert to text and alternate the sign.

**Direct translation.** The sign begins with `+1` and changes after each digit.

* Time: **O(log n)** — one step per digit.
* Space: **O(log n)** — the text.

## Project layout

| Path | Contents |
|------|----------|
| `src/alternating_digits.h` | Interface, with who frees what |
| `src/alternating_digits.c` | Solution |
| `tests/test_alternating_digits.c` | Tests |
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

* [v2-from-the-right-without-knowing-the-length](../v2-from-the-right-without-knowing-the-length/README.md): From the right, without knowing the length (`O(log n)` time, `O(1)` space)
