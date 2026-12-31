# 2366. Minimum Replacements to Sort the Array — v2: From the right, split evenly

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-replacements-to-sort-the-array/)

## Problem

One operation replaces an element by two positive numbers with the same sum. Return the fewest operations after which `nums` is sorted in non-decreasing order.

**Example**
```
[3,9,3]     → 2   (9 becomes 3 + 3 + 3)
[1,2,3,4,5] → 0
```

**Constraints**
* `1 <= nums.length <= 10^5`, `1 <= nums[i] <= 10^9`

## Approach: From the right, split evenly

> Each number must become parts no larger than what follows; use as few and as even parts as possible.

**Keep the first part large.** The last element stays as it is. Going to the left, `limit` is the largest allowed value. A number `x` needs `⌈x / limit⌉` parts, one operation less than that. Splitting evenly makes the smallest part `⌊x / parts⌋` as large as possible, which is the best limit for the next element.

* Time: **O(n)** — constant work per element.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/minimum_replacements.h` | Interface, with who frees what |
| `src/minimum_replacements.c` | Solution |
| `tests/test_minimum_replacements.c` | Tests |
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

* [v1-search-the-number-of-parts](../v1-search-the-number-of-parts/README.md): Search the number of parts (`O(n · V)` time, `O(1)` space)
