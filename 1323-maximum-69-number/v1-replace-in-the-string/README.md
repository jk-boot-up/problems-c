# 1323. Maximum 69 Number — v1: Replace in the string

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-69-number/)

## Problem

`num` consists of the digits 6 and 9. Change at most one digit (6 to 9 or 9 to 6) to get the largest number.

**Example**
```
9669 → 9969
9996 → 9999
9999 → 9999
```

**Constraints**
* `1 <= num <= 10^4`

## Approach: Replace in the string

> Convert to text and replace the first 6.

**Library calls.** `snprintf` writes the digits, `strchr` finds the leftmost 6, and `atoi` reads the changed text.

* Time: **O(log n)** — the number of digits.
* Space: **O(log n)** — the text.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum69_number.h` | Interface, with who frees what |
| `src/maximum69_number.c` | Solution |
| `tests/test_maximum69_number.c` | Tests |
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

* [v2-raise-the-first-6](../v2-raise-the-first-6/README.md): Raise the first 6 (`O(log n)` time, `O(1)` space)
