# 154. Find Minimum in Rotated Sorted Array II — v2: Binary search with duplicate shrinking

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-minimum-in-rotated-sorted-array-ii/)

## Problem

A sorted array that may contain **duplicates** was rotated. Return its minimum value.

**Example**
```
[1,3,5] → 1,   [2,2,2,0,1] → 0,   [3,1,3] → 1
```

**Constraints**
* `1 <= n <= 5000`

## Approach: Binary search with duplicate shrinking

> Compare mid with hi: bigger → minimum is right, smaller → left half, equal → just drop hi.

**Three cases.** `nums[mid] > nums[hi]`: the minimum is right of mid. `<`: it is mid or left. `==`: we cannot tell, but `nums[hi]` has a copy
at `mid`, so dropping `hi` is safe.

* Time: **O(n)** — worst case with many duplicates; O(log n) for distinct values.
* Space: **O(1)** — indices.

## Project layout

| Path | Contents |
|------|----------|
| `src/find_minimum_rotated_ii.h` | Interface, with who frees what |
| `src/find_minimum_rotated_ii.c` | Solution |
| `tests/test_find_minimum_rotated_ii.c` | Tests |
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

* [v1-search-the-drop](../v1-search-the-drop/README.md): Search the drop (`O(n)` time, `O(1)` space)
