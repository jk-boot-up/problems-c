# 813. Largest Sum of Averages — v2: One more part per round

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Dynamic Programming &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/largest-sum-of-averages/)

## Problem

Split the array into at most `k` neighbouring, non-empty parts. The score is the sum of the averages of all parts. Return the largest score.

**Example**
```
[9,1,2,3,9], k = 3     → 20.0   (9 + 2 + 9)
[1,2,3,4,5,6,7], k = 4 → 20.5
```

**Constraints**
* `1 <= k <= n <= 100`

## Approach: One more part per round

> The best score of a prefix with p parts ends with one last part; try all its beginnings.

**DP over prefixes.** `best[i]` is the largest score of the first `i` numbers with the current number of parts. With one more part, the last part begins at some `j`: `best[j] + average(j … i)`. Prefix sums give the average at once. Going from long to short prefixes, one array is enough. More parts never reduce the score, so exactly `k` parts are optimal.

* Time: **O(k · n²)** — for each number of parts, all pairs of `i` and `j`.
* Space: **O(n)** — prefix sums and one row.

## Project layout

| Path | Contents |
|------|----------|
| `src/sum_of_averages.h` | Interface, with who frees what |
| `src/sum_of_averages.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_sum_of_averages.c` | Tests |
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

* [v1-try-all-splits](../v1-try-all-splits/README.md): Try all splits (`O(2^n)` time, `O(n)` space)
