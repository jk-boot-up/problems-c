# 38. Count and Say — v1: Recursion and strspn

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/count-and-say/)

## Problem

`countAndSay(1) = "1"`; `countAndSay(n)` describes `countAndSay(n-1)` by saying, for each run of equal digits, the run length followed by the
digit. Return the `n`-th term.

**Example**
```
1 → "1",   2 → "11",   3 → "21",   4 → "1211",   5 → "111221"
```

**Constraints**
* `1 <= n <= 30`

## Approach: Recursion and strspn

> Get the previous term by a call and split it into runs with `strspn`.

**Library function.** `strspn(s, set)` returns the length of the beginning of `s` that contains only characters of `set`. With the current digit as the set, this is the length of the run. Its length and its digit are appended to the new term.

* Time: **O(Lₙ)** — `Lₙ` is the total length of all terms; the length grows by about 30 percent per term.
* Space: **O(Lₙ)** — the current terms and recursion depth `n`.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_and_say.h` | Interface, with who frees what |
| `src/count_and_say.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_count_and_say.c` | Tests |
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

* [v2-run-length-encoding](../v2-run-length-encoding/README.md): Run-length encoding (`O(L)` time, `O(L)` space)
