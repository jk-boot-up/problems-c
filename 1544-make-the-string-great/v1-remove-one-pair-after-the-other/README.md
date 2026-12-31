# 1544. Make The String Great — v1: Remove one pair after the other

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/make-the-string-great/)

## Problem

A string is **good** if no two adjacent characters are the same letter in different cases (like `"aA"`). Repeatedly remove such adjacent
pairs and return the resulting string (possibly empty).

**Example**
```
"leEeetcode" → "leetcode"
"abBAcC"     → ""
"s"          → "s"
```

**Constraints**
* `1 <= s.length <= 100`, English letters

## Approach: Remove one pair after the other

> Search a bad pair, delete it and begin again.

**Direct translation.** The two letters of a bad pair differ by exactly 32 in the character table. After a deletion, a new pair can arise, so the search begins at the front again.

* Time: **O(n²)** — up to `n / 2` deletions, each after a search.
* Space: **O(n)** — the changeable text.

## Project layout

| Path | Contents |
|------|----------|
| `src/make_string_great.h` | Interface, with who frees what |
| `src/make_string_great.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_make_string_great.c` | Tests |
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

* [v2-stack-of-letters](../v2-stack-of-letters/README.md): Stack of letters (`O(n)` time, `O(n)` space)
