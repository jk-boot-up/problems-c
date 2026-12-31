# 898. Bitwise ORs of Subarrays — v2: Values ending here

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/bitwise-ors-of-subarrays/)

## Problem

Return the number of different values of the bitwise OR over all non-empty subarrays of `arr`.

**Example**
```
[0]     → 1
[1,1,2] → 3   (1, 2, 3)
[1,2,4] → 6
```

**Constraints**
* `1 <= arr.length <= 5 * 10^4`, `0 <= arr[i] <= 10^9`

## Approach: Values ending here

> The subarrays that end at one place have at most 31 different OR values.

**Few values per end.** Extending a subarray to the left can only add bits, so for a fixed end there are at most 31 different values, one more per new bit. The values for the next end are `x` itself and every former value OR `x`. Equal ones are neighbours in this order, so a list without repeats is enough. A set collects all of them.

* Time: **O(n · 31)** — up to 31 values per element.
* Space: **O(n · 31)** — the collected values.

## Project layout

| Path | Contents |
|------|----------|
| `src/subarray_bitwise_ors.h` | Interface, with who frees what |
| `src/subarray_bitwise_ors.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `tests/test_subarray_bitwise_ors.c` | Tests |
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

* [v1-all-subarrays](../v1-all-subarrays/README.md): All subarrays (`O(n²)` time, `O(n · 31)` space)
