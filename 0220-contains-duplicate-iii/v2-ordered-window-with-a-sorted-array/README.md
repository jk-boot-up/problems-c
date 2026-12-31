# 220. Contains Duplicate III — v2: Ordered window with a sorted array

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/contains-duplicate-iii/)

## Problem

Given `nums`, `indexDiff` and `valueDiff`, return `true` if there are two indices `i != j` with `|i - j| <= indexDiff` and
`|nums[i] - nums[j]| <= valueDiff`.

**Example**
```
nums = [1,2,3,1],     indexDiff = 3, valueDiff = 0 → true
nums = [1,5,9,1,5,9], indexDiff = 2, valueDiff = 3 → false
```

**Constraints**
* `2 <= nums.length <= 10^5`, `-10^9 <= nums[i] <= 10^9`, `1 <= indexDiff <= nums.length`, `0 <= valueDiff <= 10^9`

## Approach: Ordered window with a sorted array

> Keep the last indexDiff values sorted and ask for the smallest one at least nums[i] − valueDiff.

**Sorted window.** Hold the last `indexDiff` values in a sorted array. For the new value `v`, a binary search for `v - valueDiff` finds the smallest
candidate that is not too small; if it is also at most `v + valueDiff`, return `true`.

* Time: **O(n log k)** — three binary searches per element; `memmove` also shifts up to `k` entries, which is fast in practice but O(n · k) in the worst case.
* Space: **O(k)** — the window.

## Project layout

| Path | Contents |
|------|----------|
| `src/contains_duplicate_iii.h` | Interface, with who frees what |
| `src/contains_duplicate_iii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_contains_duplicate_iii.c` | Tests |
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

* [v1-check-every-nearby-pair](../v1-check-every-nearby-pair/README.md): Check every nearby pair (`O(n · k)` time, `O(1)` space)
* [v3-buckets-over-a-sliding-window](../v3-buckets-over-a-sliding-window/README.md): Buckets over a sliding window (`O(n)` time, `O(min(n, k))` space)
