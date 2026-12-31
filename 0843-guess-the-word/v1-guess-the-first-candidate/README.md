# 843. Guess the Word — v1: Guess the first candidate

**Difficulty:** Hard &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/guess-the-word/)

## Problem

`words` holds unique six-letter words, one of them secret. `Master.guess(word)` returns the number of positions that match the secret, or -1 if the word is not in the list. Find the secret with at most `allowedGuesses` (10 to 30) calls.

**Example**
```
secret "acckzz", words ["acckzz","ccbazz","eiowzz","abcczz"] → found
secret "hamada", words ["hamada","khaled"]                    → found
```

**Constraints**
* `1 <= words.length <= 100`

## Approach: Guess the first candidate

> Take any remaining word and filter by the answer.

**Filter only.** Every guess still removes all words that contradict the answer, but the guess is not chosen carefully, so an unlucky list can need more calls.

* Time: **O(g · n)** — one filter per guess.
* Space: **O(n)** — the candidates.

## Project layout

| Path | Contents |
|------|----------|
| `src/guess_the_word.h` | Interface, with who frees what |
| `src/guess_the_word.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_guess_the_word.c` | Tests |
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

* [v2-minimax-guess](../v2-minimax-guess/README.md): Minimax guess (`O(g · n²)` time, `O(n)` space)
