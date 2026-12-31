# 680. Valid Palindrome II — v2: Two pointers with one skip

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Two Pointers &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/valid-palindrome-ii/)

## Problem

Return `true` if `s` can be a palindrome after deleting **at most one** character.

**Example**
```
"aba" → true,   "abca" → true (delete 'c'),   "abc" → false
```

**Constraints**
* `1 <= s.length <= 10^5`

## Approach: Two pointers with one skip

> Compare from both ends; at the first mismatch, try skipping either the left or the right character.

**One chance.** Move inward while the ends match. At the first mismatch, the answer is whether `s[l+1..r]` or `s[l..r-1]` is a palindrome.

* Time: **O(n)** — at most two extra linear checks.
* Space: **O(1)** — indices only.

## Project layout

| Path | Contents |
|------|----------|
| `src/valid_palindrome_ii.h` | Interface, with who frees what |
| `src/valid_palindrome_ii.c` | Solution |
| `tests/test_valid_palindrome_ii.c` | Tests |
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

* [v1-delete-each-letter-once](../v1-delete-each-letter-once/README.md): Delete each letter once (`O(n²)` time, `O(n)` space)
