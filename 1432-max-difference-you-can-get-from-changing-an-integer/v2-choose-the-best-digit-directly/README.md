# 1432. Max Difference You Can Get From Changing an Integer — v2: Choose the best digit directly

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/max-difference-you-can-get-from-changing-an-integer/)

## Problem

Choose a digit `x` and a digit `y` and replace every `x` in `num` by `y`. Do this twice independently, giving `a` and `b`; no leading zero is allowed. Return the largest `a - b`.

**Example**
```
555 → 888   (999 − 111)
9   → 8
```

**Constraints**
* `1 <= num <= 10^8`

## Approach: Choose the best digit directly

> The leftmost digit that can be improved decides.

**Largest and smallest result.** For the largest, turn the first digit that is not 9 into 9. For the smallest, turn the first digit into 1 if it is not 1 already. If it is, turn the first later digit above 1 into 0; the digit 1 itself must not become 0, because it leads the number.

* Time: **O(log num)** — a few passes over the digits.
* Space: **O(log num)** — the digits as text.

## Project layout

| Path | Contents |
|------|----------|
| `src/max_difference_digits.h` | Interface, with who frees what |
| `src/max_difference_digits.c` | Solution |
| `tests/test_max_difference_digits.c` | Tests |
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

* [v1-try-all-replacements](../v1-try-all-replacements/README.md): Try all replacements (`O(log num)` time, `O(log num)` space)
