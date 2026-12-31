# 136. Single Number — v1: Hash set toggling

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/single-number/)

## Problem

Every element of a non-empty array appears **twice** except one. Find that one, in linear time and constant extra space.

**Example**
```
[2,2,1] → 1,   [4,1,2,1,2] → 4,   [1] → 1
```

**Constraints**
* `1 <= nums.length <= 3 * 10^4`

## Approach: Hash set toggling

> Add a value when first seen and remove it when seen again; one value remains.

**`HashMap`.** `add` returns false for the second copy, so remove it then. The set ends with the single value.

* Time: **O(n)** — one pass of O(1) average set operations.
* Space: **O(n)** — up to n/2 values in the set.

## Project layout

| Path | Contents |
|------|----------|
| `src/single_number.h` | Interface, with who frees what |
| `src/single_number.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_single_number.c` | Tests |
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

* [v2-xor-everything](../v2-xor-everything/README.md): XOR everything (`O(n)` time, `O(1)` space)
