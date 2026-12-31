# 91. Decode Ways — v2: Two rolling variables

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/decode-ways/)

## Problem

Letters map to numbers `A=1 … Z=26`. Given a digit string `s`, return how many ways it can be decoded. `"06"` is not valid (no leading zeros).

**Example**
```
"12" → 2 ("AB", "L"),   "226" → 3,   "06" → 0
```

**Constraints**
* `1 <= s.length <= 100`; digits only.

## Approach: Two rolling variables

> ways(i) = ways(i−1) if the last digit is 1–9, plus ways(i−2) if the last two digits form 10–26.

**Fibonacci-like DP.** `cur = (one-digit valid ? prev1 : 0) + (two-digit 10..26 ? prev2 : 0)`, shifting the two previous counts forward.

* Time: **O(n)** — one pass.
* Space: **O(1)** — two counts.

## Project layout

| Path | Contents |
|------|----------|
| `src/decode_ways.h` | Interface, with who frees what |
| `src/decode_ways.c` | Solution |
| `tests/test_decode_ways.c` | Tests |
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

* [v1-recursion](../v1-recursion/README.md): Recursion (`O(2ⁿ)` time, `O(n)` space)
