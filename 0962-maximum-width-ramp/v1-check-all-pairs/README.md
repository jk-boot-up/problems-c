# 962. Maximum Width Ramp — v1: Check all pairs

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Monotonic Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximum-width-ramp/)

## Problem

A ramp is a pair `i < j` with `nums[i] <= nums[j]`; its width is `j - i`. Return the largest width, or 0.

**Example**
```
[6,0,8,2,1,5]         → 4   (0 at 1, 5 at 5)
[9,8,1,0,1,9,4,0,4,1] → 7
```

**Constraints**
* `2 <= nums.length <= 5 * 10^4`

## Approach: Check all pairs

> For every start, look for the last end that fits.

**Brute force.** Search from the right for each start and stop at the first fitting value, or as soon as the width cannot beat the best.

* Time: **O(n²)** — all pairs in the worst case.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/maximum_width_ramp.h` | Interface, with who frees what |
| `src/maximum_width_ramp.c` | Solution |
| `tests/test_maximum_width_ramp.c` | Tests |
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

* [v2-sort-the-indices-by-value](../v2-sort-the-indices-by-value/README.md): Sort the indices by value (`O(n log n)` time, `O(n)` space)
* [v3-stack-of-possible-starts](../v3-stack-of-possible-starts/README.md): Stack of possible starts (`O(n)` time, `O(n)` space)
