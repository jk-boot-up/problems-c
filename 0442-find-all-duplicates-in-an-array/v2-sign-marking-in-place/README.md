# 442. Find All Duplicates in an Array — v2: Sign marking in place

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-all-duplicates-in-an-array/)

## Problem

`nums` has `n` values in `[1, n]`, each appearing once or twice. Return all values that appear twice, in O(n) time and O(1) extra space.

**Example**
```
[4,3,2,7,8,2,3,1] → [2,3],   [1,1,2] → [1],   [1] → []
```

**Constraints**
* `1 <= n <= 10^5`

## Approach: Sign marking in place

> Flip the sign at index v−1 when you see v; finding it already negative means v is a duplicate.

**Signs as flags.** For each `v = |nums[i]|`: if `nums[v-1]` is already negative, `v` has been seen: record it; otherwise negate it.

* Time: **O(n)** — one pass.
* Space: **O(1)** — apart from the copy and output.

## Project layout

| Path | Contents |
|------|----------|
| `src/find_all_duplicates.h` | Interface, with who frees what |
| `src/find_all_duplicates.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_find_all_duplicates.c` | Tests |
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

* [v1-hash-set](../v1-hash-set/README.md): Hash set (`O(n)` time, `O(n)` space)
