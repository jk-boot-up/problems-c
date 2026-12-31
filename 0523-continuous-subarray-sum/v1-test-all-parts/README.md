# 523. Continuous Subarray Sum — v1: Test all parts

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/continuous-subarray-sum/)

## Problem

Return `true` if `nums` has a contiguous subarray of length **at least 2** whose sum is a multiple of `k` (0 counts as a multiple).

**Example**
```
nums = [23,2,4,6,7], k = 6  → true   ([2,4])
nums = [23,2,6,4,7], k = 6  → true   (whole array, 42)
nums = [23,2,6,4,7], k = 13 → false
```

**Constraints**
* `1 <= nums.length <= 10^5`, `0 <= nums[i] <= 10^9`, `1 <= k <= 2^31 - 1`

## Approach: Test all parts

> Extend each start and check the remainder of the sum.

**Brute force.** Only parts with at least two numbers count. The sum is kept as a remainder, so it cannot overflow.

* Time: **O(n²)** — all pairs of start and end.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/continuous_subarray_sum.h` | Interface, with who frees what |
| `src/continuous_subarray_sum.c` | Solution |
| `tests/test_continuous_subarray_sum.c` | Tests |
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

* [v2-prefix-remainders-in-a-hash-map](../v2-prefix-remainders-in-a-hash-map/README.md): Prefix remainders in a hash map (`O(n)` time, `O(min(n, k))` space)
