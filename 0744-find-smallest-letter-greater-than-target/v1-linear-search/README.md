# 744. Find Smallest Letter Greater Than Target — v1: Linear search

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-smallest-letter-greater-than-target/)

## Problem

`letters` is sorted (non-decreasing) and contains at least two different letters. Return the smallest letter strictly greater than `target`,
or `letters[0]` if none is.

**Example**
```
letters = [c,f,j], target = a → c;  target = c → f;  letters = [x,x,y,y], target = z → x
```

**Constraints**
* `2 <= letters.length <= 10^4`

## Approach: Linear search

> Return the first letter that is larger than the target.

**One pass.** The letters are sorted, so the first larger one is also the smallest. If there is none, the search begins again at the first letter.

* Time: **O(n)** — up to all letters.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/smallest_letter_greater_than_target.h` | Interface, with who frees what |
| `src/smallest_letter_greater_than_target.c` | Solution |
| `tests/test_smallest_letter_greater_than_target.c` | Tests |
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

* [v2-upper-bound-binary-search](../v2-upper-bound-binary-search/README.md): Upper-bound binary search (`O(log n)` time, `O(1)` space)
