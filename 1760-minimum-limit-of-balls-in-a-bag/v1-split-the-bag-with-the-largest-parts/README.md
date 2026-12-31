# 1760. Minimum Limit of Balls in a Bag — v1: Split the bag with the largest parts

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

## Approach: Split the bag with the largest parts

> Give each operation to the bag whose largest part is currently the biggest.

**Heap of bags.** Each original bag remembers into how many parts it is divided; its largest part is `⌈size / parts⌉`. Every operation adds one part to the bag at the top. Correct, but the number of operations can be huge.

* Time: **O((n + k) log n)** — `k` operations.
* Space: **O(n)** — the heap.

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_bag_limit.h` | Interface, with who frees what |
| `src/minimum_bag_limit.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/heap.h` | Binary heap written from scratch |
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

* [v2-search-the-largest-bag-size](../v2-search-the-largest-bag-size/README.md): Search the largest bag size (`O(n log V)` time, `O(1)` space)
