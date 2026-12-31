# 187. Repeated DNA Sequences — v1: Set of substrings

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/repeated-dna-sequences/)

## Problem

A DNA string uses the letters `A`, `C`, `G`, `T`. Return every 10-letter substring that occurs **more than once**, each reported once.

**Example**
```
"AAAAACCCCCAAAAACCCCCCAAAAAGGGTTT" → ["AAAAACCCCC","CCCCCAAAAA"]
"AAAAAAAAAAAAA"                    → ["AAAAAAAAAA"]
```

**Constraints**
* `1 <= s.length <= 10^5`

## Approach: Set of substrings

> Slice every 10-letter window and remember it in a set of strings.

**Substring set.** For each start, take the 10-letter substring. Adding it to `seen` fails for a repeat; report it the first time that
happens.

* Time: **O(n · L)** — `L = 10` characters copied and hashed per window.
* Space: **O(n · L)** — the stored substrings.

## Project layout

| Path | Contents |
|------|----------|
| `src/repeated_dna.h` | Interface, with who frees what |
| `src/repeated_dna.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_repeated_dna.c` | Tests |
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

* [v2-rolling-2-bit-encoding](../v2-rolling-2-bit-encoding/README.md): Rolling 2-bit encoding (`O(n)` time, `O(n)` space)
