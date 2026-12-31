# 468. Validate IP Address — v2: Split and check each part

**Difficulty:** Medium &nbsp;|&nbsp; **Topic:** Strings &nbsp;|&nbsp; [LeetCode](https://leetcode.com/problems/validate-ip-address/)

## Problem

Return `"IPv4"`, `"IPv6"` or `"Neither"`. IPv4 has four decimal parts from 0 to 255 without leading zeros, separated by dots. IPv6 has eight parts of 1 to 4 hexadecimal digits, separated by colons
(leading zeros allowed).

**Example**
```
"172.16.254.1"                     → "IPv4"
"2001:0db8:85a3:0:0:8A2E:0370:7334" → "IPv6"
"256.256.256.256"                  → "Neither"
```

**Constraints**
* only English letters, digits, `.` and `:`

## Approach: Split and check each part

> The separator decides the type; then every part must pass a short list of rules.

**Validate parts.** `strcspn` gives the length of each part up to the next separator; nothing is copied, and empty parts are noticed too. For IPv4 require four parts, each 1 to 3 digits, no leading zero unless it is `0`, and at most 255. For IPv6
require eight parts, each 1 to 4 hex digits.

* Time: **O(n)** — every character is looked at a constant number of times.
* Space: **O(1)** — the parts stay inside the string.

## Project layout

| Path | Contents |
|------|----------|
| `src/validate_ip_address.h` | Interface, with who frees what |
| `src/validate_ip_address.c` | Solution |
| `tests/test_validate_ip_address.c` | Tests |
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

* [v1-regular-expressions](../v1-regular-expressions/README.md): Regular expressions (`O(n)` time, `O(1)` space)
