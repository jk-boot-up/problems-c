# 541. Reverse String II — v2: Reverse in blocks

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reverse-string-ii/)

## Problem

For every `2k` letters from the start, reverse the first `k`. At the end, if fewer than `k` letters are left, reverse them all.

**Example**
```
"abcdefg", k = 2 → "bacdfeg"
"abcd", k = 2    → "bacd"
```

**Constraints**
* `1 <= s.length, k <= 10^4`

## Approach: Reverse in blocks

> Jump forward by 2k and reverse the first k letters of each block.

**Two pointers per block.** A block starts at `from`; its reversed part ends at `from + k - 1` or at the end of the string, whichever comes first.

* Time: **O(n)** — each letter moves at most once.
* Space: **O(n)** — the changed copy of the string.

## Project layout

| Path | Contents |
|------|----------|
| `src/reverse_string_two.h` | Interface, with who frees what |
| `src/reverse_string_two.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_reverse_string_two.c` | Tests |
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

* [v1-build-the-result-piece-by-piece](../v1-build-the-result-piece-by-piece/README.md): Build the result piece by piece (`O(n)` time, `O(n)` space)
