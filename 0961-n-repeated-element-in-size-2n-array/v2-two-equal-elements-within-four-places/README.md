# 961. N-Repeated Element in Size 2N Array — v2: Two equal elements within four places

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Arrays & Hashing &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/n-repeated-element-in-size-2n-array/)

## Problem

`nums` has `2n` elements and `n + 1` different values; one value occurs `n` times. Return it.

**Example**
```
[1,2,3,3]         → 3
[2,1,2,5,3,2]     → 2
[5,1,5,2,5,3,5,4] → 5
```

**Constraints**
* `2 <= n <= 5000`

## Approach: Two equal elements within four places

> The element fills half of the array, so two copies must be close together.

**Pigeonhole.** If all copies were at least four places apart, `n` copies would need `4(n - 1) + 1` places, which is more than `2n` for `n >= 2`. So somewhere two copies have a distance of at most three; all other values occur only once. Compare each element with the three before it.

* Time: **O(n)** — three comparisons per element.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/repeated_n_times.h` | Interface, with who frees what |
| `src/repeated_n_times.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_repeated_n_times.c` | Tests |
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
