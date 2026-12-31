# 96. Unique Binary Search Trees — v3: Catalan formula

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/unique-binary-search-trees/)

## Problem

Return the number of structurally unique BSTs that store exactly the values `1..n`.

**Example**
```
n = 3 → 5,   n = 1 → 1
```

**Constraints**
* `1 <= n <= 19`

## Approach: Catalan formula

> Compute the result directly from the previous Catalan number.

**Closed form.** The numbers 1, 1, 2, 5, 14, … are the Catalan numbers with `C(k+1) = C(k) · 2(2k+1) / (k+2)`. The division always comes out even.

* Time: **O(n)** — one step per number.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/unique_bs_ts.h` | Interface, with who frees what |
| `src/unique_bs_ts.c` | Solution |
| `tests/test_unique_bs_ts.c` | Tests |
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

* [v1-recursion-over-the-root](../v1-recursion-over-the-root/README.md): Recursion over the root (`O(3ⁿ)` time, `O(n)` space)
* [v2-catalan-dp](../v2-catalan-dp/README.md): Catalan DP (`O(n²)` time, `O(n)` space)
