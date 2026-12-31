# 1512. Number of Good Pairs — v2: Running counts

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-good-pairs/)

## Problem

A pair `(i, j)` is good if `nums[i] == nums[j]` and `i < j`. Return the number of good pairs.

**Example**
```
[1,2,3,1,1,3] → 4,   [1,1,1,1] → 6,   [1,2,3] → 0
```

**Constraints**
* `1 <= nums.length <= 100`; `1 <= nums[i] <= 100`

## Approach: Running counts

> Each new copy of a value pairs with every earlier copy of it.

**Count as you go.** When a value appears for the k-th time, it forms `k - 1` new pairs; add the current count before incrementing it.

* Time: **O(n)** — one pass.
* Space: **O(1)** — 101 counters.

## Project layout

| Path | Contents |
|------|----------|
| `src/number_of_good_pairs.h` | Interface, with who frees what |
| `src/number_of_good_pairs.c` | Solution |
| `tests/test_number_of_good_pairs.c` | Tests |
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

* [v1-compare-all-pairs](../v1-compare-all-pairs/README.md): Compare all pairs (`O(n²)` time, `O(1)` space)
