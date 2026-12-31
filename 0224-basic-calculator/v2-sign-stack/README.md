# 224. Basic Calculator — v2: Sign stack

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/basic-calculator/)

## Problem

Evaluate a valid expression string `s` containing non-negative integers, `+`, `-`, parentheses and spaces. `-` may also be unary
(e.g. `"-(2 + 3)"`). Do not use `eval`.

**Example 1**
```
Input:  s = "1 + 1"
Output: 2
```

**Example 2**
```
Input:  s = " 2-1 + 2 "
Output: 3
```

**Example 3**
```
Input:  s = "(1+(4+5+2)-3)+(6+8)"
Output: 23
```

**Constraints**
* `1 <= s.length <= 3 * 10^5`; the result and intermediate values fit in 32-bit integers.

## Approach: Sign stack

> Keep a running result and sign; on '(' push them and start fresh, on ')' fold the inner result back in.

**Result + sign, with a stack for parentheses.** Read numbers digit by digit; on `+`/`-` add `sign * number` to `result` and set the
next sign. On `(`, push the current `result` and `sign`, then reset both. On `)`, finish the inner number, then
`result = pushedResult + pushedSign * result`.

* Time: **O(n)** — one pass.
* Space: **O(n)** — the stack grows with parenthesis depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/basic_calculator.h` | Interface, with who frees what |
| `src/basic_calculator.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_basic_calculator.c` | Tests |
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

* [v1-recursion-for-brackets](../v1-recursion-for-brackets/README.md): Recursion for brackets (`O(n)` time, `O(n)` space)
