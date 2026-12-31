# 336. Palindrome Pairs — v2: Split each word and look up the reverse

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Hashmap &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/palindrome-pairs/)

## Problem

Return all pairs `[i, j]`, `i != j`, for which `words[i] + words[j]` is a palindrome. All words are different.

**Example**
```
["abcd","dcba","lls","s","sssll"] → [[0,1],[1,0],[3,2],[2,4]]
["bat","tab","cat"]               → [[0,1],[1,0]]
["a",""]                          → [[0,1],[1,0]]
```

**Constraints**
* up to `5000` words with up to `300` letters

## Approach: Split each word and look up the reverse

> If one part of a word is a palindrome, the reverse of the other part is the partner.

**Two cases.** Map each reversed word to its index. Split a word into `left + right`. If `left` is a palindrome and `right` is the reverse of another word, that word belongs in front. If `right` is a palindrome and `left` is the reverse of another word, it belongs behind. Skip the empty right part in the second case, as the same pair is found by the other word.

* Time: **O(w · l²)** — `w` words of length `l`, each with `l` splits that cost O(l).
* Space: **O(w · l)** — the map.

## Project layout

| Path | Contents |
|------|----------|
| `src/palindrome_pairs.h` | Interface, with who frees what |
| `src/palindrome_pairs.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_palindrome_pairs.c` | Tests |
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

* [v1-test-all-pairs](../v1-test-all-pairs/README.md): Test all pairs (`O(w² · l)` time, `O(1)` space)
