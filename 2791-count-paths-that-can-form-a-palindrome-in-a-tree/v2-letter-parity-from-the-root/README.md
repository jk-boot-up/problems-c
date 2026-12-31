# 2791. Count Paths That Can Form a Palindrome in a Tree — v2: Letter parity from the root

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Tree &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-paths-that-can-form-a-palindrome-in-a-tree/)

## Problem

A tree is given by `parent`; `s[i]` is the letter on the edge from `i` to its parent. Return the number of pairs `u < v` for which the letters on the path between them can be rearranged into a palindrome.

**Example**
```
parent = [-1,0,0,1,1,2], s = "acaabc" → 8
parent = [-1,0,0,0,0], s = "aaaaa"    → 10
```

**Constraints**
* `1 <= n <= 10^5`

## Approach: Letter parity from the root

> The parities of a path are the XOR of the masks of its two ends.

**Bit masks.** For every node, bit `c` tells whether letter `c` occurs an odd number of times on the way from the root. On the path `u–v`, the common part cancels out: its parity mask is `mask[u] ^ mask[v]`. A palindrome allows at most one odd letter. So for each node, count earlier nodes with the same mask or a mask that differs in one of the 26 bits.

* Time: **O(26 · n)** — 27 lookups per node.
* Space: **O(n)** — masks and map.

## Project layout

| Path | Contents |
|------|----------|
| `src/palindrome_paths.h` | Interface, with who frees what |
| `src/palindrome_paths.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_palindrome_paths.c` | Tests |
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

* [v1-compare-all-pairs-of-masks](../v1-compare-all-pairs-of-masks/README.md): Compare all pairs of masks (`O(n²)` time, `O(n)` space)
