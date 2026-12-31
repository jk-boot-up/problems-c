# 89. Gray Code — v2: Formula i ^ (i >> 1)

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Bit Manipulation &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/gray-code/)

## Problem

Return any `n`-bit Gray code sequence: `2^n` integers starting at 0, each appearing once, where consecutive values (and the last and first)
differ in exactly one bit.

**Example**
```
n = 2 → [0,1,3,2],   n = 1 → [0,1]
```

**Constraints**
* `1 <= n <= 16`

## Approach: Formula i ^ (i >> 1)

> The i-th Gray code is i XOR (i >> 1); consecutive codes differ in exactly one bit.

**Binary-reflected Gray code.** `g(i) = i ^ (i >> 1)`. Going from `i` to `i + 1` flips a run of low bits; the XOR with the shifted value
cancels all but one of those flips.

* Time: **O(2ⁿ)** — one formula per code.
* Space: **O(1)** — apart from the output.

## Project layout

| Path | Contents |
|------|----------|
| `src/gray_code.h` | Interface, with who frees what |
| `src/gray_code.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_gray_code.c` | Tests |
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

* [v1-mirror-the-list](../v1-mirror-the-list/README.md): Mirror the list (`O(2ⁿ)` time, `O(1)` space)
