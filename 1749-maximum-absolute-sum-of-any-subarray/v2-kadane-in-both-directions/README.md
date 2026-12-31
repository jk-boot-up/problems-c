# 1749. Maximum Absolute Sum of Any Subarray — v2: Kadane in both directions

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-absolute-sum-of-any-subarray/)

## Problem

Return the largest absolute value of the sum of any (possibly empty) subarray.

**Example**
```
[1,-3,2,3,-4]    → 5   ([2,3])
[2,-5,1,-4,3,-2] → 8   ([-5,1,-4])
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: Kadane in both directions

> Follow the largest and the smallest sum that end at each position.

**Two running sums.** `high` is the largest sum of a subarray that ends here, or 0; `low` is the smallest one, or 0. The answer is the largest of all `high` and `-low`.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_absolute_sum.h` | Interface, with who frees what |
| `src/maximum_absolute_sum.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximum_absolute_sum.c` | Tests |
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

* [v1-extend-from-each-start](../v1-extend-from-each-start/README.md): Extend from each start (`O(n²)` time, `O(1)` space)
* [v3-highest-minus-lowest-prefix](../v3-highest-minus-lowest-prefix/README.md): Highest minus lowest prefix (`O(n)` time, `O(1)` space)
