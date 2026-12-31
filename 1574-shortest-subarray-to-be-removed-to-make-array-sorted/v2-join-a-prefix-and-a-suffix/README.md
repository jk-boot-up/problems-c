# 1574. Shortest Subarray to be Removed to Make Array Sorted — v2: Join a prefix and a suffix

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/shortest-subarray-to-be-removed-to-make-array-sorted/)

## Problem

Remove one subarray (possibly empty) so that the remaining elements never fall. Return its smallest length.

**Example**
```
[1,2,3,10,4,2,3,5] → 3   (remove [10,4,2])
[5,4,3,2,1]        → 4
[1,2,3]            → 0
```

**Constraints**
* `1 <= arr.length <= 10^5`

## Approach: Join a prefix and a suffix

> What remains is a sorted beginning and a sorted end that fit together.

**Two pointers.** Find the start `right` of the longest sorted suffix. Removing everything before it is a first answer. Then go through the sorted prefix: for each `left`, move `right` forward until `arr[right] >= arr[left]`; the part between them must go. Larger `left` values need larger partners, so `right` never moves back.

* Time: **O(n)** — both pointers move only forward.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/shortest_subarray_to_remove.h` | Interface, with who frees what |
| `src/shortest_subarray_to_remove.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_shortest_subarray_to_remove.c` | Tests |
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

* [v1-binary-search-in-the-sorted-end](../v1-binary-search-in-the-sorted-end/README.md): Binary search in the sorted end (`O(n log n)` time, `O(1)` space)
