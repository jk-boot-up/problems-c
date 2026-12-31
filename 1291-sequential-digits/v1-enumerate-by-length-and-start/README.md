# 1291. Sequential Digits — v1: Enumerate by length and start

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Enumeration &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sequential-digits/)

## Problem

A number has **sequential digits** if each digit is one more than the previous (like `1234`). Return all such numbers in `[low, high]`,
sorted.

**Example**
```
low = 100,  high = 300   → [123,234]
low = 1000, high = 13000 → [1234,2345,3456,4567,5678,6789,12345]
```

**Constraints**
* `10 <= low <= high <= 10^9`

## Approach: Enumerate by length and start

> There are only 36 numbers with consecutive increasing digits; generate them in order and keep those in range.

**Enumerate.** Such a number is fixed by its length `L` (2..9) and first digit `s` (1..10-L). Loop over lengths, then starts; within a length
the numbers increase with the start, and longer numbers are bigger, so they come out sorted. Each is a substring of `"123456789"`.

* Time: **O(1)** — 36 candidates.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/sequential_digits.h` | Interface, with who frees what |
| `src/sequential_digits.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_sequential_digits.c` | Tests |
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

* [v2-queue-of-growing-numbers](../v2-queue-of-growing-numbers/README.md): Queue of growing numbers (`O(1)` time, `O(1)` space)
