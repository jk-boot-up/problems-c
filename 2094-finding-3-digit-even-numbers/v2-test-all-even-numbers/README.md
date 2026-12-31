# 2094. Finding 3-Digit Even Numbers — v2: Test all even numbers

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Enumeration &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/finding-3-digit-even-numbers/)

## Problem

Choose three of the given digits and join them in any order. Return all different even numbers without a leading zero, in ascending order.

**Example**
```
[2,1,3,0]   → [102,120,130,132,210,230,302,310,312,320]
[2,2,8,8,2] → [222,228,282,288,822,828,882]
[3,7,5]     → []
```

**Constraints**
* `3 <= digits.length <= 100`

## Approach: Test all even numbers

> There are only 450 candidates, so check for each one whether its digits are available.

**Turn the question around.** Count the given digits. Then go through 100, 102, …, 998 and compare the digits of each number with the counters. The results are sorted and different automatically.

* Time: **O(n)** — counting the digits; the 450 candidates are a constant.
* Space: **O(1)** — ten counters, besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/three_digit_even.h` | Interface, with who frees what |
| `src/three_digit_even.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_three_digit_even.c` | Tests |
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

* [v1-combine-all-triples](../v1-combine-all-triples/README.md): Combine all triples (`O(n³)` time, `O(1)` space)
