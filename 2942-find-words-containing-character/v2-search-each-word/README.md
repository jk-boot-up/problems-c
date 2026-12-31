# 2942. Find Words Containing Character — v2: Search each word

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/find-words-containing-character/)

## Problem

Return the indices of all words that contain the letter `x`, in any order.

**Example**
```
["leet","code"], "e"            → [0,1]
["abc","bcd","aaaa","cbc"], "a" → [0,2]
["abc","bcd","aaaa","cbc"], "z" → []
```

**Constraints**
* up to `50` words with up to `50` letters

## Approach: Search each word

> Collect the indices of the words in which the letter is found.

**strchr.** It returns a pointer to the first occurrence or `NULL`, and stops at the first hit.

* Time: **O(L)** — `L` is the number of all letters.
* Space: **O(1)** — besides the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/words_containing.h` | Interface, with who frees what |
| `src/words_containing.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_words_containing.c` | Tests |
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

* [v1-a-set-of-letters-per-word](../v1-a-set-of-letters-per-word/README.md): A set of letters per word (`O(L)` time, `O(1)` space)
