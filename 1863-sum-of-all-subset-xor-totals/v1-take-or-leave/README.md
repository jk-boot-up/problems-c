# 1863. Sum of All Subset XOR Totals — v1: Take or leave

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sum-of-all-subset-xor-totals/)

## Problem

Return the sum of the XOR of all subsets of `nums`. The empty subset gives 0; equal subsets from different places count separately.

**Example**
```
[1,3]         → 6    (0 + 1 + 3 + 2)
[5,1,6]       → 28
[3,4,5,6,7,8] → 480
```

**Constraints**
* `1 <= nums.length <= 12`

## Approach: Take or leave

> Build all subsets recursively and pass their XOR along.

**Recursion.** At each number, the subset splits into one with and one without it. At the end, the XOR of the subset is the result of this branch.

* Time: **O(2^n)** — one leaf per subset.
* Space: **O(n)** — recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/subset_xor_totals.h` | Interface, with who frees what |
| `src/subset_xor_totals.c` | Solution |
| `tests/test_subset_xor_totals.c` | Tests |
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

* [v2-each-bit-counts-in-half-of-the-subsets](../v2-each-bit-counts-in-half-of-the-subsets/README.md): Each bit counts in half of the subsets (`O(n)` time, `O(1)` space)
