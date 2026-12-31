# 2197. Replace Non-Coprime Numbers in Array — v2: Merge with the stack top

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/replace-non-coprime-numbers-in-array/)

## Problem

As long as two neighbours have a common divisor greater than 1, replace them by their least common multiple. The order does not change the result. Return the final array.

**Example**
```
[6,4,3,2,7,6,2] → [12,7,6]
[2,2,1,1,3,3,3] → [2,1,1,3]
```

**Constraints**
* `1 <= n <= 10^5`; final values are at most `10^8`

## Approach: Merge with the stack top

> After each merge, the new value may also fit to the number before it, so keep merging with the stack.

**Finished part on a stack.** The stack never holds two neighbours that could be merged. For a new number: while it has a common divisor with the top, remove the top and continue with the LCM. Then push. Dividing before multiplying keeps the values small.

* Time: **O(n log V)** — each number is pushed and popped at most once; `log V` for Euclid's algorithm.
* Space: **O(n)** — the stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/replace_non_coprimes.h` | Interface, with who frees what |
| `src/replace_non_coprimes.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_replace_non_coprimes.c` | Tests |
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

* [v1-search-from-the-beginning](../v1-search-from-the-beginning/README.md): Search from the beginning (`O(n² · log V)` time, `O(n)` space)
