# 1636. Sort Array by Increasing Frequency — v2: Sort by count, then value

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Sorting &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/sort-array-by-increasing-frequency/)

## Problem

Sort `nums` by increasing frequency of the values. Values with the same frequency are in decreasing order.

**Example**
```
[1,1,2,2,2,3]          → [3,1,1,2,2,2]
[2,3,1,3,2]            → [1,3,3,2,2]
[-1,1,-6,4,5,-6,1,4,1] → [5,-1,4,4,-6,-6,1,1,1]
```

**Constraints**
* `1 <= nums.length <= 100`, `-100 <= nums[i] <= 100`

## Approach: Sort by count, then value

> Count every value and sort with a comparison function: rare values first, larger values first among equals.

**Two keys.** Count with a hash map. Compare two numbers first by count, then by value in reverse.

* Time: **O(n log n)** — sorting.
* Space: **O(n)** — the counts, and each number together with its count.

## Project layout

| Path | Contents |
|------|----------|
| `src/frequency_sort.h` | Interface, with who frees what |
| `src/frequency_sort.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_frequency_sort.c` | Tests |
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

* [v1-repeatedly-pick-the-rarest](../v1-repeatedly-pick-the-rarest/README.md): Repeatedly pick the rarest (`O(U²) + O(n)` time, `O(U)` space)
