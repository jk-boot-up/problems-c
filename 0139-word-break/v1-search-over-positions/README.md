# 139. Word Break — v1: Search over positions

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** 1D DP &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/word-break/)

## Problem

Return `true` if `s` can be split into a sequence of one or more words from `wordDict` (words may be reused).

**Example**
```
s = "leetcode", wordDict = ["leet","code"]            → true
s = "applepenapple", wordDict = ["apple","pen"]       → true
s = "catsandog", wordDict = ["cats","dog","sand","and","cat"] → false
```

**Constraints**
* `1 <= s.length <= 300`; `1 <= wordDict.length <= 1000`; `1 <= wordDict[i].length <= 20`

## Approach: Search over positions

> Each position is a node, and each fitting word leads to a later position.

**Breadth-first search.** Begin at position 0. From each position, try every word of the dictionary; if it fits, its end is the next position. Marks make sure that each position is handled once. The word can be split if the end is reached.

* Time: **O(n · W)** — `W` is the total length of all words in the dictionary.
* Space: **O(n)** — queue and marks.

## Project layout

| Path | Contents |
|------|----------|
| `src/word_break.h` | Interface, with who frees what |
| `src/word_break.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_word_break.c` | Tests |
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

* [v2-dp-over-prefixes](../v2-dp-over-prefixes/README.md): DP over prefixes (`O(n · L²)` time, `O(n + D)` space)
