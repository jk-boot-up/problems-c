# 2574. Left and Right Sum Differences — v2: One running difference

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/left-and-right-sum-differences/)

## Problem

`leftSum[i]` is the sum of all numbers left of `i`, `rightSum[i]` the sum of all to its right. Return `|leftSum[i] - rightSum[i]|` for each index.

**Example**
```
[10,4,8,3] → [15,1,11,22]
[1]        → [0]
```

**Constraints**
* up to `1000` numbers

## Approach: One running difference

> Going one step further moves a number from the right sum to the left sum.

**Two sums.** At first, everything is on the right. At index `i`, remove the number from the right sum, write the difference, then add it to the left sum.

* Time: **O(n)** — two passes.
* Space: **O(1)** — besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/left_right_differences.h` | Interface, with who frees what |
| `src/left_right_differences.c` | Solution |
| `tests/test_left_right_differences.c` | Tests |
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

* [v1-two-arrays](../v1-two-arrays/README.md): Two arrays (`O(n)` time, `O(n)` space)
