# 278. First Bad Version — v1: Binary search for the boundary

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Binary Search &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/first-bad-version/)

## Problem

Versions `1..n` were released in order. Once a version is bad, every later version is bad too. Given an API `isBadVersion(v)`, find the
first bad version while calling the API as few times as possible.

In this project the API is passed as a function pointer.

**Example**
```
n = 5, first bad = 4 → 4   (isBad(3) = false, isBad(5) = true, isBad(4) = true)
n = 1, first bad = 1 → 1
```

**Constraints**
* `1 <= bad <= n <= 2^31 - 1`

## Approach: Binary search for the boundary

> Bad versions form a suffix; binary search for where the suffix starts.

**Lower bound.** Keep `lo..hi` containing the answer. Test the middle: if it is bad, the answer is at `mid` or to its left (`hi = mid`);
otherwise it is to the right (`lo = mid + 1`). Compute `mid = lo + (hi - lo) / 2` so `lo + hi` cannot overflow.

* Time: **O(log n)** — about 31 API calls at most.
* Space: **O(1)**.

## Project layout

| Path | Contents |
|------|----------|
| `src/first_bad_version.h` | Interface, with who frees what |
| `src/first_bad_version.c` | Solution |
| `tests/test_first_bad_version.c` | Tests |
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

* [v2-jumps-by-powers-of-two](../v2-jumps-by-powers-of-two/README.md): Jumps by powers of two (`O(log n)` time, `O(1)` space)
