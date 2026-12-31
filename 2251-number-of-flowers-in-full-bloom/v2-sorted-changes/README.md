# 2251. Number of Flowers in Full Bloom — v2: Sorted changes

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-flowers-in-full-bloom/)

## Problem

Flower `i` blooms from `start` to `end`, both inclusive. Person `j` arrives at time `people[j]`. Return for every person how many flowers are in bloom.

**Example**
```
[[1,6],[3,7],[9,12],[4,13]], people = [2,3,7,11] → [1,2,2,2]
[[1,10],[3,3]], people = [3,3,2]                 → [2,2,1]
```

**Constraints**
* up to `5 * 10^4` flowers and people, times up to `10^9`

## Approach: Sorted changes

> Add 1 at every start and subtract 1 after every end; the running sum is the number of open flowers.

**Sweep line.** A sorted array stores the changes. Turning them into running sums gives, for each point of change, the number of flowers from then on. A binary search finds the last change before a person arrives.

* Time: **O((n + p) log n)** — sorting and binary searches.
* Space: **O(n)** — up to 2n points of change.

## Project layout

| Path | Contents |
|------|----------|
| `src/flowers_in_full_bloom.h` | Interface, with who frees what |
| `src/flowers_in_full_bloom.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_flowers_in_full_bloom.c` | Tests |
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

* [v1-check-every-flower-for-every-person](../v1-check-every-flower-for-every-person/README.md): Check every flower for every person (`O(n · p)` time, `O(1)` space)
* [v3-started-minus-ended](../v3-started-minus-ended/README.md): Started minus ended (`O((n + p) log n)` time, `O(n)` space)
