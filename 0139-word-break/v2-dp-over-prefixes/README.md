# 139. Word Break — v2: DP over prefixes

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

## Approach: DP over prefixes

> ok[i] is true when the first i characters split into words: some earlier ok[j] plus a dictionary word s[j..i).

**Prefix DP.** `ok[0] = true`. For each end `i`, look back at most `maxLen` characters: `ok[i]` is true if some `ok[j]` is true and
the part of `s` from `j` up to `i` is in the dictionary (a `HashMap`).

* Time: **O(n · L²)** — n ends × up to L starts × O(L) substring hashing (L = longest word).
* Space: **O(n + D)** — the dp array and the dictionary set.

## Project layout

| Path | Contents |
|------|----------|
| `src/word_break.h` | Interface, with who frees what |
| `src/word_break.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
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

* [v1-search-over-positions](../v1-search-over-positions/README.md): Search over positions (`O(n · W)` time, `O(n)` space)
