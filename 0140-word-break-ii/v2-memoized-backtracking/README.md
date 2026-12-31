# 140. Word Break II — v2: Memoized backtracking

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Backtracking &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/word-break-ii/)

## Problem

Return every way to split `s` into a space-separated sentence of dictionary words (words may be reused), in any order.

**Example**
```
s = "catsanddog", wordDict = ["cat","cats","and","sand","dog"] → ["cats and dog","cat sand dog"]
s = "catsandog", same dict → []
```

**Constraints**
* `1 <= s.length <= 20`

## Approach: Memoized backtracking

> Backtrack over dictionary-word prefixes, memoizing all sentences for each suffix.

**Memo on the start index.** `sentences(i)` lists all sentences for `s[i..]`: for each dictionary word that starts at `i`, prepend it to every
sentence of the remainder. Cache the results per index in an array.

* Time: **O(2ⁿ)** — the number of sentences itself can be exponential.
* Space: **O(2ⁿ)** — the memoized sentences.

## Project layout

| Path | Contents |
|------|----------|
| `src/word_break_ii.h` | Interface, with who frees what |
| `src/word_break_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_word_break_ii.c` | Tests |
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

* [v1-backtracking-without-memory](../v1-backtracking-without-memory/README.md): Backtracking without memory (`O(2ⁿ · n)` time, `O(n + W)` space)
