# 1190. Reverse Substrings Between Each Pair of Parentheses — v2: Walk through the brackets

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Stack &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/reverse-substrings-between-each-pair-of-parentheses/)

## Problem

Reverse the text in each pair of matching brackets, from the innermost outwards, and return the result without brackets.

**Example**
```
"(abcd)"        → "dcba"
"(u(love)i)"    → "iloveu"
"(ed(et(oc))el)" → "leetcode"
```

**Constraints**
* `1 <= s.length <= 2000`, brackets are balanced

## Approach: Walk through the brackets

> Jump from each bracket to its partner and turn around: every letter is read once, in the final order.

**Wormholes.** Reversing a bracketed part means reading it from the other end. Find the partner of every bracket with a stack. Then walk: at a bracket, jump to its partner and change direction; write every letter you pass.

* Time: **O(n)** — each position is visited a constant number of times.
* Space: **O(n)** — partners and stack.

## Project layout

| Path | Contents |
|------|----------|
| `src/reverse_parentheses.h` | Interface, with who frees what |
| `src/reverse_parentheses.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `tests/test_reverse_parentheses.c` | Tests |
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

* [v1-reverse-with-a-stack-of-positions](../v1-reverse-with-a-stack-of-positions/README.md): Reverse with a stack of positions (`O(n²)` time, `O(n)` space)
