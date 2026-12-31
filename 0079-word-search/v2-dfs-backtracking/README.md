# 79. Word Search — v2: DFS backtracking

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/word-search/)

## Problem

Given an `m × n` grid of letters and a `word`, return `true` if the word can be traced through **adjacent** cells (horizontally or
vertically), using each cell at most once.

**Example**
```
Input:  board = [["A","B","C","E"],["S","F","C","S"],["A","D","E","E"]]
        word = "ABCCED" → true,  "SEE" → true,  "ABCB" → false
```

**Constraints**
* `1 <= m, n <= 6`; `1 <= word.length <= 15`

## Approach: DFS backtracking

> DFS from every cell, matching one letter per step and marking cells as used along the current path.

**Backtracking.** Try each cell as the start. `dfs(r, c, i)` fails if out of bounds or the letter differs from `word[i]`; otherwise
mark the cell (`'#'`), try the four neighbours for `i + 1`, then restore the letter.

* Time: **O(m·n·3^L)** — each start explores up to 3 new directions per letter (the cell it came from is used).
* Space: **O(L)** — the recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/word_search.h` | Interface, with who frees what |
| `src/word_search.c` | Solution |
| `tests/test_word_search.c` | Tests |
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

* [v1-extend-all-paths-at-the-same-time](../v1-extend-all-paths-at-the-same-time/README.md): Extend all paths at the same time (`O(m · n · 3^L)` time, `O(m · n · 3^L)` space)
