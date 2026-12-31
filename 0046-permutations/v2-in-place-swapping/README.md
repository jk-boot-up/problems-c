# 46. Permutations — v2: In-place swapping

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/permutations/)

## Problem

Given an array `nums` of **distinct** integers, return all possible permutations, in any order.

**Example**
```
Input:  nums = [1,2,3]
Output: [[1,2,3],[1,3,2],[2,1,3],[2,3,1],[3,2,1],[3,1,2]]
```

**Constraints**
* `1 <= nums.length <= 6`; values are distinct.

## Approach: In-place swapping

> Fix positions left to right by swapping each remaining value into the current position.

**Swap into place.** `permute(i)`: positions `0..i-1` are fixed. For each `j >= i`, swap `nums[i]` and `nums[j]`, recurse with `i + 1`,
then swap back. At `i == n`, record the array.

* Time: **O(n · n!)** — n! permutations, each copied in O(n).
* Space: **O(n)** — the recursion depth (no "used" array needed).

## Project layout

| Path | Contents |
|------|----------|
| `src/permutations.h` | Interface, with who frees what |
| `src/permutations.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_permutations.c` | Tests |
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

* [v1-path-with-used-flags](../v1-path-with-used-flags/README.md): Path with used flags (`O(n · n!)` time, `O(n)` space)
