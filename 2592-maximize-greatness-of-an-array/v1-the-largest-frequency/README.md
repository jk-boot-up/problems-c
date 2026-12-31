# 2592. Maximize Greatness of an Array — v1: The largest frequency

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximize-greatness-of-an-array/)

## Problem

Rearrange `nums` into `perm`. The greatness is the number of indices with `perm[i] > nums[i]`. Return the largest possible greatness.

**Example**
```
[1,3,5,2,1,3,1] → 4
[1,2,3,4]       → 3
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: The largest frequency

> Only equal values stand in the way: the answer is n minus the largest count.

**Counting argument.** In sorted order, pair each number with the one `m` places later, where `m` is the largest number of equal values. That one is always larger, which gives `n - m` pairs. More is impossible: the `m` equal numbers need `m` chains, each of which ends in one unbeaten number.

* Time: **O(n)** — one pass with a hash map.
* Space: **O(n)** — the counts.

## Project layout

| Path | Contents |
|------|----------|
| `src/maximize_greatness.h` | Interface, with who frees what |
| `src/maximize_greatness.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_maximize_greatness.c` | Tests |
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

* [v2-beat-the-smallest-open-value](../v2-beat-the-smallest-open-value/README.md): Beat the smallest open value (`O(n log n)` time, `O(1)` space)
