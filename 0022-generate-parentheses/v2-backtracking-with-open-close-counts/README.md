# 22. Generate Parentheses — v2: Backtracking with open/close counts

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/generate-parentheses/)

## Problem

Given `n` pairs of parentheses, generate all combinations of **well-formed** parentheses.

**Example**
```
Input:  n = 3
Output: ["((()))","(()())","(())()","()(())","()()()"]
```

**Constraints**
* `1 <= n <= 8`

## Approach: Backtracking with open/close counts

> Add '(' while some remain, and ')' only when it would close an open one.

**Track open and close counts.** Append `(` if `open < n`; append `)` if `close < open`. A string of length `2n` built this way is
always valid, and every valid string is reached exactly once.

* Time: **O(4ⁿ / √n)** — the number of valid strings (the Catalan number), each of length 2n.
* Space: **O(n)** — the recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/generate_parentheses.h` | Interface, with who frees what |
| `src/generate_parentheses.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_generate_parentheses.c` | Tests |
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

* [v1-generate-everything-and-test](../v1-generate-everything-and-test/README.md): Generate everything and test (`O(4ⁿ · n)` time, `O(n)` space)
