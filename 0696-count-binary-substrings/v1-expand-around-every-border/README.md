# 696. Count Binary Substrings — v1: Expand around every border

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-binary-substrings/)

## Problem

Count the substrings of a binary string `s` that have equally many 0s and 1s with all 0s together and all 1s together. Repeated substrings count each time.

**Example**
```
"00110011" → 6   (0011, 01, 1100, 10, 0011, 01)
"10101"    → 4
```

**Constraints**
* `1 <= s.length <= 10^5`

## Approach: Expand around every border

> At each place where the digit changes, expand outwards while both sides stay uniform.

**Expand.** Every valid substring is centred on a border. From each border step left and right as long as the characters match the two sides.

* Time: **O(n)** — in total the expansions cannot exceed the run lengths; each is at most O(n).
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/count_binary_substrings.h` | Interface, with who frees what |
| `src/count_binary_substrings.c` | Solution |
| `tests/test_count_binary_substrings.c` | Tests |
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

* [v2-compare-neighbouring-runs](../v2-compare-neighbouring-runs/README.md): Compare neighbouring runs (`O(n)` time, `O(1)` space)
