# 1658. Minimum Operations to Reduce X to Zero — v1: Look up the matching start

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-operations-to-reduce-x-to-zero/)

## Problem

In one operation, remove the leftmost or rightmost element of `nums` and subtract it from `x`. Return the minimum number of operations to
make `x` exactly 0, or `-1`.

**Example**
```
nums = [1,1,4,2,3],    x = 5  → 2   (remove 3 and 2)
nums = [5,6,7,8,9],    x = 4  → -1
nums = [3,2,20,1,1,3], x = 10 → 5
```

**Constraints**
* `1 <= nums.length <= 10^5`, `1 <= nums[i] <= 10^4`, `1 <= x <= 10^9`

## Approach: Look up the matching start

> Store all sums from the left and combine them with sums from the right.

**Hash map.** `left` maps the sum of the first `i` numbers to `i`. Then take numbers from the right one after the other and look up the missing rest. Both parts may not overlap, so together they contain at most `n` numbers.

* Time: **O(n)** — two passes with one map access per step.
* Space: **O(n)** — the sums.

## Project layout

| Path | Contents |
|------|----------|
| `src/min_operations_reduce_x.h` | Interface, with who frees what |
| `src/min_operations_reduce_x.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_min_operations_reduce_x.c` | Tests |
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

* [v2-longest-middle-window](../v2-longest-middle-window/README.md): Longest middle window (`O(n)` time, `O(1)` space)
