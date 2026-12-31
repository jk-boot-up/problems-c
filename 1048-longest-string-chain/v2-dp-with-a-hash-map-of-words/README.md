# 1048. Longest String Chain — v2: DP with a hash map of words

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/longest-string-chain/)

## Problem

`wordA` is a predecessor of `wordB` if inserting exactly one letter somewhere in `wordA` gives `wordB`. Return the length of the longest chain of words in
which each is a predecessor of the next.

**Example**
```
["a","b","ba","bca","bda","bdca"]      → 4   (a, ba, bda, bdca)
["xbc","pcxbcf","xb","cxbc","pcxbc"]   → 5
["abcd","dbqca"]                       → 1
```

**Constraints**
* up to `1000` words of length up to `16`

## Approach: DP with a hash map of words

> Process words from short to long; removing each letter in turn finds every possible predecessor by lookup.

**Delete instead of insert.** Sort by length. For each word, delete each letter once and look the result up in a map from word to its longest chain. The chain for
this word is one more than the best found.

* Time: **O(n log n + n · L²)** — `L` deletions per word, each building a string of length `L`.
* Space: **O(n · L)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/longest_string_chain.h` | Interface, with who frees what |
| `src/longest_string_chain.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_longest_string_chain.c` | Tests |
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

* [v1-compare-every-pair-of-words](../v1-compare-every-pair-of-words/README.md): Compare every pair of words (`O(n² · L)` time, `O(n)` space)
