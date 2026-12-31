# 921. Minimum Add to Make Parentheses Valid — v2: Balance counter

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/minimum-add-to-make-parentheses-valid/)

## Problem

Return the fewest parentheses that must be inserted to make `s` valid.

**Example**
```
"())" → 1
"(((" → 3
```

**Constraints**
* `1 <= s.length <= 1000`, only `(` and `)`

## Approach: Balance counter

> Count open brackets; a closing one without a partner needs a new opening one.

**Two needs.** `open` counts opening brackets still waiting. A `)` closes one of them; if there is none, one `(` must be added. At the end, each waiting bracket needs a `)`.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/min_add_parentheses.h` | Interface, with who frees what |
| `src/min_add_parentheses.c` | Solution |
| `tests/test_min_add_parentheses.c` | Tests |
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

* [v1-stack-of-unmatched-brackets](../v1-stack-of-unmatched-brackets/README.md): Stack of unmatched brackets (`O(n)` time, `O(n)` space)
