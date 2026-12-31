# 1221. Split a String in Balanced Strings — v2: Cut at every zero

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Greedy &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/split-a-string-in-balanced-strings/)

## Problem

The balanced string `s` has equally many `L` and `R`. Split it into as many balanced parts as possible and return their number.

**Example**
```
"RLRRLLRLRL" → 4   (RL, RRLL, RL, RL)
"RLRRRLLRLL" → 2   (RL, RRRLLRLL)
"LLLLRRRR"   → 1
```

**Constraints**
* `2 <= s.length <= 1000`

## Approach: Cut at every zero

> Whenever as many L as R were read, a part can be closed.

**Cut as early as possible.** Count `L` as +1 and `R` as -1. Each time the balance is 0, a balanced part ends. Cutting there is never bad: the rest is balanced too.

* Time: **O(n)** — one pass.
* Space: **O(1)**

## Project layout

| Path | Contents |
|------|----------|
| `src/balanced_split.h` | Interface, with who frees what |
| `src/balanced_split.c` | Solution |
| `tests/test_balanced_split.c` | Tests |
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

* [v1-stack-of-open-letters](../v1-stack-of-open-letters/README.md): Stack of open letters (`O(n)` time, `O(n)` space)
