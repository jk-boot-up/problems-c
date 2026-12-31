# 1470. Shuffle the Array — v2: Two numbers in one place

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/shuffle-the-array/)

## Problem

Given `nums = [x1,…,xn,y1,…,yn]`, return `[x1,y1,x2,y2,…,xn,yn]`.

**Example**
```
nums = [2,5,1,3,4,7], n = 3 → [2,3,5,4,1,7]
```

**Constraints**
* `1 <= n <= 500`

## Approach: Two numbers in one place

> Pack each pair into one integer and unpack from the end.

**In place.** The numbers are at most 1000, so they fit into 10 bits. Place `i` of the first half gets the partner in the higher bits. Unpacking from the last pair to the first never overwrites a pair that is still needed.

* Time: **O(n)** — two passes.
* Space: **O(1)** — the array is reused.

## Project layout

| Path | Contents |
|------|----------|
| `src/shuffle_the_array.h` | Interface, with who frees what |
| `src/shuffle_the_array.c` | Solution |
| `tests/test_shuffle_the_array.c` | Tests |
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

* [v1-interleave-halves](../v1-interleave-halves/README.md): Interleave halves (`O(n)` time, `O(n)` space)
