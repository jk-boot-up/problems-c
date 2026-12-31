# 3151. Special Array I — v1: Compare with the expected pattern

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Array &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/special-array-i/)

## Problem

An array is special if, of any two neighbours, one is even and the other odd. Return whether `nums` is special.

**Example**
```
[1]       → true
[2,1,4]   → true
[4,3,1,6] → false
```

**Constraints**
* `1 <= nums.length <= 100`

## Approach: Compare with the expected pattern

> The first element fixes the parity of every other index.

**Index and value together.** In a special array, value and index change their parity in step. So `nums[i] + i` has the same parity everywhere, namely that of `nums[0]`. Each element is tested on its own, without its neighbour.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/special_array.h` | Interface, with who frees what |
| `src/special_array.c` | Solution |
| `tests/test_special_array.c` | Tests |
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

* [v2-compare-neighbouring-parities](../v2-compare-neighbouring-parities/README.md): Compare neighbouring parities (`O(n)` time, `O(1)` space)
