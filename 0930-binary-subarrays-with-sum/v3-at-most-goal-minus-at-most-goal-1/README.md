# 930. Binary Subarrays With Sum — v3: At most goal minus at most goal − 1

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/binary-subarrays-with-sum/)

## Problem

Return how many non-empty subarrays of a binary array have the sum `goal`.

**Example**
```
[1,0,1,0,1], goal = 2 → 4
[0,0,0,0,0], goal = 0 → 15
```

**Constraints**
* `1 <= nums.length <= 3 * 10^4`

## Approach: At most goal minus at most goal − 1

> Counting subarrays with a sum of at most k is a plain sliding window; two such counts give the exact number.

**Difference of two counts.** With a window whose sum is at most `k`, each right end contributes as many subarrays as the window is long. `atMost(goal) - atMost(goal - 1)` leaves exactly those with sum `goal`.

* Time: **O(n)** — two passes with a window.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/binary_subarrays_with_sum.h` | Interface, with who frees what |
| `src/binary_subarrays_with_sum.c` | Solution |
| `tests/test_binary_subarrays_with_sum.c` | Tests |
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

* [v1-all-subarrays](../v1-all-subarrays/README.md): All subarrays (`O(n²)` time, `O(1)` space)
* [v2-prefix-sums](../v2-prefix-sums/README.md): Prefix sums (`O(n)` time, `O(n)` space)
