# 678. Valid Parenthesis String — v1: All possible balances

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/valid-parenthesis-string/)

## Problem

`s` contains `(`, `)` and `*`, where `*` can be `(`, `)` or empty. Return `true` if some choice makes `s` a valid parentheses string.

**Example**
```
"()" → true,   "(*)" → true,   "(*))" → true,   ")(" → false
```

**Constraints**
* `1 <= s.length <= 100`

## Approach: All possible balances

> Store every number of open brackets that is possible after each character.

**Set of states.** An opening bracket raises each possible balance by 1, a closing one lowers it, and a star allows both or no change. Negative balances are dropped. At the end, 0 must be possible.

* Time: **O(n²)** — up to `n` balances per character.
* Space: **O(n)** — the possible balances.

## Project layout

| Path | Contents |
|------|----------|
| `src/valid_parenthesis_string.h` | Interface, with who frees what |
| `src/valid_parenthesis_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_valid_parenthesis_string.c` | Tests |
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

* [v2-range-of-open-counts](../v2-range-of-open-counts/README.md): Range of open counts (`O(n)` time, `O(1)` space)
