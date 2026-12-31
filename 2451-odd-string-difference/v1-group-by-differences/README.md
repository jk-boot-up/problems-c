# 2451. Odd String Difference — v1: Group by differences

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/odd-string-difference/)

## Problem

All words have equal length. The differences between neighbouring letters are the same for all words except one. Return this word.

**Example**
```
["adc","wzy","abc"]       → "abc"
["aaa","bob","ccc","ddd"] → "bob"
```

**Constraints**
* `3 <= words.length <= 100`, words of `2` to `20` letters

## Approach: Group by differences

> Write the differences as a text key and look for the key that occurs once.

**Hash map.** One map stores the count for each key, another one the last index. The key with count 1 belongs to the answer.

* Time: **O(n · m)** — one key per word.
* Space: **O(m)** — only two different keys, of length `m`.

## Project layout

| Path | Contents |
|------|----------|
| `src/odd_string.h` | Interface, with who frees what |
| `src/odd_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_odd_string.c` | Tests |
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

* [v2-the-first-three-decide](../v2-the-first-three-decide/README.md): The first three decide (`O(n · m)` time, `O(1)` space)
