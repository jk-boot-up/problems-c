# 212. Word Search II — v2: Trie + backtracking

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Trie &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/word-search-ii/)

## Problem

Given an `m × n` board of letters and a list of `words`, return all words that can be formed by a path of **adjacent** cells
(horizontally or vertically). A cell may be used at most once per word. Return the words in any order.

**Example**
```
Input:  board = [["o","a","a","n"],["e","t","a","e"],["i","h","k","r"],["i","f","l","v"]]
        words = ["oath","pea","eat","rain"]
Output: ["eat","oath"]
```

**Constraints**
* `1 <= m, n <= 12`; `1 <= words.length <= 3 * 10^4`; `1 <= words[i].length <= 10`

## Approach: Trie + backtracking

> Put all words in a trie and DFS the board once; the trie prunes any path that is not a prefix of some word.

**Shared trie.** Build a trie of all words, storing the full word at its end node. DFS from every cell, following the trie child for
the cell's letter; mark cells as used (`'#'`) during the path. When a node holds a word, record it and clear it (no duplicates).
Prune leaf nodes once they are exhausted.

* Time: **O(m·n·3^L)** — from each cell, a path of length up to L branches into at most 3 new directions per step.
* Space: **O(total letters)** — the trie (plus O(L) recursion).

## Project layout

| Path | Contents |
|------|----------|
| `src/word_search_ii.h` | Interface, with who frees what |
| `src/word_search_ii.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_word_search_ii.c` | Tests |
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

* [v1-separate-dfs-for-every-word](../v1-separate-dfs-for-every-word/README.md): Separate DFS for every word (`O(W·m·n·3^L)` time, `O(L)` space)
