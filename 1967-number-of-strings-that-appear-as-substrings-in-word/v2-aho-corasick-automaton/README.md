# 1967. Number of Strings That Appear as Substrings in Word — v2: Aho-Corasick automaton

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** String Matching &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/number-of-strings-that-appear-as-substrings-in-word/)

## Problem

Return how many of the strings in `patterns` occur as a substring of `word`; equal patterns count separately.

**Example**
```
["a","abc","bc","d"], "abc"   → 3
["a","b","c"], "aaaaabbbbb"   → 2
["a","a","a"], "ab"           → 3
```

**Constraints**
* up to `100` patterns, all strings up to `100` letters

## Approach: Aho-Corasick automaton

> Put all patterns into a trie with failure links and read the word only once.

**All patterns at once.** Each trie node stands for a prefix of some pattern. Its failure link leads to the longest proper suffix that is also in the trie; missing edges are replaced by the edge of the failure node. While reading the word, mark the reached nodes. A pattern occurs if its node or a node whose failure chain leads there was marked, so pass the marks along the links, deepest nodes first.

* Time: **O(L + |word|)** — `L` is the total length of the patterns, times 26 for the edges.
* Space: **O(L)** — the trie nodes.

## Project layout

| Path | Contents |
|------|----------|
| `src/count_patterns_in_word.h` | Interface, with who frees what |
| `src/count_patterns_in_word.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_count_patterns_in_word.c` | Tests |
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

* [v1-search-each-pattern](../v1-search-each-pattern/README.md): Search each pattern (`O(p · |word| · m)` time, `O(1)` space)
