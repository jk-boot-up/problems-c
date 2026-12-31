# 1108. Defanging an IP Address — v1: Read and print with the library

**Difficulty:** Easy &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/defanging-an-ip-address/)

## Problem

Return the IP address with every `.` replaced by `[.]`.

**Example**
```
"1.1.1.1" → "1[.]1[.]1[.]1"
```

**Constraints**
* a valid IPv4 address

## Approach: Read and print with the library

> Let sscanf take the address apart and snprintf put it together again.

**Two calls.** `sscanf` reads the four numbers, and `snprintf` writes them with a bracketed dot between them. This needs a valid address, as the task promises.

* Time: **O(n)** — one pass inside the library.
* Space: **O(n)** — the result.

## Project layout

| Path | Contents |
|------|----------|
| `src/defang_ip_address.h` | Interface, with who frees what |
| `src/defang_ip_address.c` | Solution |
| `src/alloc.h` | Memory allocation that stops the program when memory runs out |
| `src/util.h` | Small helpers: min / max, comparators, copies |
| `tests/test_defang_ip_address.c` | Tests |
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

* [v2-copy-with-replacement](../v2-copy-with-replacement/README.md): Copy with replacement (`O(n)` time, `O(n)` space)
