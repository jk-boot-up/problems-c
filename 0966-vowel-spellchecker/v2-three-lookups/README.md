# 966. Vowel Spellchecker — v2: Three lookups

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Hash Map &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/vowel-spellchecker/)

## Problem

For each query, return the first rule that applies: the exact word; the first word in the list that is equal apart from upper and lower case; the first word that is equal if, in addition, any vowel may be replaced by any other vowel; otherwise `""`.

**Example**
```
wordlist = ["KiTe","kite","hare","Hare"]
queries: "kite" → "kite", "Kite" → "KiTe", "HARE" → "hare", "Hear" → "", "keti" → "KiTe", "keet" → ""
```

**Constraints**
* up to `5000` words and queries of up to `7` letters

## Approach: Three lookups

> Exact words, words in lower case, and words with masked vowels each get their own table.

**Normal forms.** Two words match under a rule if their normal forms are equal: lower case for the second rule, and lower case with every vowel replaced by `*` for the third. Store the first word for each normal form; going through the list from the end, earlier words replace later ones.

* Time: **O(w + q)** — `w` words and `q` queries of constant length.
* Space: **O(w)** — three maps.

## Project layout

| Path | Contents |
|------|----------|
| `src/vowel_spellchecker.h` | Interface, with who frees what |
| `src/vowel_spellchecker.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/hash_map.h` | Hash table written from scratch: buckets, chaining, resizing |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_vowel_spellchecker.c` | Tests |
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

* [v1-compare-with-every-word](../v1-compare-with-every-word/README.md): Compare with every word (`O(w · q)` time, `O(1)` space)
