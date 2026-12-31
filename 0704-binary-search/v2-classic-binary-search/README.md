# 704. Binary Search — v2: Classic binary search

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-search/)

## Problem

Given a sorted array of **distinct** integers and a `target`, return its index or `-1`, in O(log n).

**Example**
```
nums = [-1,0,3,5,9,12]:  target 9 → 4,  target 2 → -1
```

**Constraints**
* `1 <= nums.length <= 10^4`; sorted ascending and distinct.

## Approach: Classic binary search

> Compare with the middle value and discard the half that cannot contain the target.

**Closed interval.** Keep `[lo, hi]`; compare `nums[mid]` with the target and move `lo = mid + 1` or `hi = mid - 1`. Use
`(lo + hi) >>> 1` so the sum cannot overflow.

* Time: **O(log n)** — the range halves each step.
* Space: **O(1)** — three indices.

## Project layout

| Path | Contents |
|------|----------|
| `src/binary_search.h` | Interface, with who frees what |
| `src/binary_search.c` | Solution |
| `tests/test_binary_search.c` | Tests |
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

* [v1-linear-search](../v1-linear-search/README.md): Linear search (`O(n)` time, `O(1)` space)
