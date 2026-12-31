# 567. Permutation in String — v1: Remove found letters

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Sliding Window &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/permutation-in-string/)

## Problem

Return `true` if `s2` contains a permutation of `s1` as a substring.

**Example**
```
s1 = "ab", s2 = "eidbaooo" → true ("ba"),   s1 = "ab", s2 = "eidboaoo" → false
```

**Constraints**
* `1 <= s1.length, s2.length <= 10^4`; lowercase letters.

## Approach: Remove found letters

> For each start, strike out the letters of s1 one after the other.

**Brute force.** Begin a new list of the wanted letters at every index of `s2`. Each following letter must still be in the list and is removed. If the list becomes empty, a permutation is found.

* Time: **O(n · m²)** — `m` is the length of `s1`; each removal searches the list.
* Space: **O(m)** — the list.

## Project layout

| Path | Contents |
|------|----------|
| `src/permutation_in_string.h` | Interface, with who frees what |
| `src/permutation_in_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_permutation_in_string.c` | Tests |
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

* [v2-fixed-window-with-counts](../v2-fixed-window-with-counts/README.md): Fixed window with counts (`O(n)` time, `O(1)` space)
