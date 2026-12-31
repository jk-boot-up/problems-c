# 384. Shuffle an Array — v2: Fisher–Yates shuffle

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Randomized &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/shuffle-an-array/)

## Problem

Implement `ShuffleArray`:

* `ShuffleArray(int[] nums)`
* `int[] reset()` — the original array.
* `int[] shuffle()` — a random permutation; all `n!` permutations equally likely.

**Example**
```
nums = [1,2,3]
shuffle() → e.g. [3,1,2], reset() → [1,2,3], shuffle() → e.g. [1,3,2]
```

**Constraints**
* `1 <= nums.length <= 50`, values unique

## Approach: Fisher–Yates shuffle

> Fisher–Yates: fill positions from the end, each with a random pick from the not-yet-placed prefix.

**Fisher–Yates.** For `i` from `n - 1` down to 1, swap `a[i]` with `a[j]` for a uniform `j` in `0..i`. Every element is equally likely to
land in position `i`, and the rest is shuffled the same way, giving `n · (n-1) · … · 1` equally likely outcomes.

* Time: **O(n)** — per shuffle.
* Space: **O(n)** — the original copy.

## Project layout

| Path | Contents |
|------|----------|
| `src/shuffle_array.h` | Interface, with who frees what |
| `src/shuffle_array.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_shuffle_array.c` | Tests |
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

* [v1-draw-from-a-list](../v1-draw-from-a-list/README.md): Draw from a list (`O(n²)` time, `O(n)` space)
