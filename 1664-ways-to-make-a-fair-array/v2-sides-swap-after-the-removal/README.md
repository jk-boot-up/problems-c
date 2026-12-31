# 1664. Ways to Make a Fair Array — v2: Sides swap after the removal

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Prefix Sum &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/ways-to-make-a-fair-array/)

## Problem

Return the number of indices whose removal leaves an array in which the sum at even indices equals the sum at odd indices.

**Example**
```
[2,1,6,4] → 1   (remove index 1: 2 + 4 = 6)
[1,1,1]   → 3
[1,2,3]   → 0
```

**Constraints**
* `1 <= nums.length <= 10^5`

## Approach: Sides swap after the removal

> Removing an element turns even indices on its right into odd ones and vice versa.

**Four sums.** Keep the even and odd sums on the left and on the right of the current index. After removing it, the even sum is `leftEven + rightOdd` and the odd sum `leftOdd + rightEven`.

* Time: **O(n)** — two passes.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/ways_to_make_fair.h` | Interface, with who frees what |
| `src/ways_to_make_fair.c` | Solution |
| `tests/test_ways_to_make_fair.c` | Tests |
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

* [v1-remove-and-add-up](../v1-remove-and-add-up/README.md): Remove and add up (`O(n²)` time, `O(1)` space)
