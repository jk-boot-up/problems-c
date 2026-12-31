# 3480. Maximize Subarrays After Removing One Conflicting Pair — v1: Remove each pair and count

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Enumeration &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/maximize-subarrays-after-removing-one-conflicting-pair/)

## Problem

The array contains `1 … n`. Remove exactly one of the conflicting pairs; then count the non-empty subarrays that do not contain both numbers of any remaining pair. Return the largest possible count.

**Example**
```
n = 4, [[2,3],[1,4]]       → 9
n = 5, [[1,2],[2,5],[3,5]] → 12
```

**Constraints**
* `2 <= n <= 10^5`, up to `2n` pairs

## Approach: Remove each pair and count

> Count all valid subarrays for every choice.

**Brute force.** Without the removed pair, one pass over all right ends with the largest left partner is enough.

* Time: **O(p · (n + p))** — one count per pair.
* Space: **O(n)** — the limit for each right end.

## Project layout

| Path | Contents |
|------|----------|
| `src/remove_conflicting_pair.h` | Interface, with who frees what |
| `src/remove_conflicting_pair.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_remove_conflicting_pair.c` | Tests |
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

* [v2-the-two-strongest-limits](../v2-the-two-strongest-limits/README.md): The two strongest limits (`O(n + p)` time, `O(n + p)` space)
