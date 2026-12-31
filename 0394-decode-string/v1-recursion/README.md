# 394. Decode String — v1: Recursion

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/decode-string/)

## Problem

Decode a string encoded as `k[encoded]`, meaning `encoded` repeated `k` times. Encodings may be nested; digits only appear as repeat counts.

**Example**
```
"3[a]2[bc]" → "aaabcbc",   "3[a2[c]]" → "accaccacc",   "2[abc]3[cd]ef" → "abcabccdcdcdef"
```

**Constraints**
* `1 <= s.length <= 30`; output length at most `10^5`.

## Approach: Recursion

> Each opening bracket starts a call that decodes the inner part.

**The call stack replaces the stacks.** A shared position moves through the string. `decode` reads letters until a closing bracket or the end. After a number, it skips the bracket, calls itself for the inner part and repeats the answer.

* Time: **O(output)** — every letter of the output is written once per nesting level.
* Space: **O(output)** — the parts and the recursion depth.

## Project layout

| Path | Contents |
|------|----------|
| `src/decode_string.h` | Interface, with who frees what |
| `src/decode_string.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/vec.h` | Growable array and string buffer |
| `tests/test_decode_string.c` | Tests |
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

* [v2-two-stacks](../v2-two-stacks/README.md): Two stacks (`O(output)` time, `O(output)` space)
