# 1760. Minimum Limit of Balls in a Bag — v2: Search the largest bag size

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-limit-of-balls-in-a-bag/)

## Problem

One operation divides a bag of balls into two non-empty bags. With at most `maxOperations`, return the smallest possible size of the largest bag.

**Example**
```
[9], maxOperations = 2       → 3
[2,4,8,2], maxOperations = 4 → 2
```

**Constraints**
* `1 <= nums.length <= 10^5`, values up to `10^9`

## Approach: Search the largest bag size

> For a limit, the number of splits is easy to count; find the smallest limit that is affordable.

**Binary search on the answer.** To bring a bag of `x` balls to at most `limit`, it must become `⌈x / limit⌉` bags, which takes `(x - 1) / limit` operations. A larger limit needs no more operations, so the smallest feasible one can be searched.

* Time: **O(n log V)** — `V` is the largest bag.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_bag_limit.h` | Interface, with who frees what |
| `src/minimum_bag_limit.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_minimum_bag_limit.c` | Tests |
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

* [v1-split-the-bag-with-the-largest-parts](../v1-split-the-bag-with-the-largest-parts/README.md): Split the bag with the largest parts (`O((n + k) log n)` time, `O(n)` space)
