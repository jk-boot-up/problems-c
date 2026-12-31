# Specification: LeetCode problem collection in C

What every problem in this collection must contain, and how the collection is kept. It mirrors the Java collection `gradle-java`:
the same 1,100 problems with the same versions, written in C.

## 1. One problem

* Each problem has its own folder, `NNNN-slug/`, with a README holding the statement, examples, constraints and a table of its versions.
* Different solutions are separate versions (v1, v2, v3 …), ordered from the simplest to the most efficient, at most five.
* Every version is a standalone project: solution, tests, Makefile, README, guide on how to run it, and animation.

## 2. Code

* C11, built with `make`, GCC or Clang. Only the standard library; 468 v1 also uses the POSIX header `regex.h`.
* Hash tables, heaps, growable arrays and string buffers are written from scratch (`tools/helpers/`) and copied into the projects that use them.
* Every header says what its functions do and who frees the memory.
* Memory comes from `xmalloc`, `xcalloc` and `xrealloc` (`alloc.h`), which stop with a message when there is none left, so no result is used unchecked.
* The middle of a range is `lo + (hi - lo) / 2`, which cannot overflow.
* Tests cover the examples from the statement and edge cases, and all versions of a problem pass the same tests. They run with the
  address and undefined-behaviour sanitizers, and fail if memory leaks.
* Every version states its time and space complexity.

## 3. Animation

Every version has `animation/index.html`, a single file that works offline: a step-by-step walkthrough with narration that can be turned
off, a complexity chart, and Light, Medium and Dark themes.

The narration uses the voice "Amy" by default. She runs in the browser and comes from `https://jk-boot-up.github.io/voice/amy.js`, so she sounds the same on every computer; the list on the page also has the computer's own voices, which read when Amy cannot be loaded.
The voice picked in the player is remembered.

The walkthrough is driven by one player bar at the bottom, the same on all the websites (`https://jk-boot-up.github.io/player/player.js`): Back, Play, Next, a line to move along, and the sound. Voice, speed and colours are in its Settings. Offline, the page shows its own buttons.

## 4. Index

`index.html` (searchable) and `README.md` list every problem, version and animation in the best order for learning.

In `index.html`, the problem titles and the version names open the animation player directly; separate "code" links open the project, and "how to run" links open the run guide of the version. All of them open in a new tab.

## 5. How to run each project

* A step-by-step guide explains how to run every project and every version of it.
* It exists in three formats with the same content: `RUNNING.html`, `RUNNING.pdf` and `RUNNING.md`.
* It covers installing the tools, getting the code, finding a project, running one version and reading its output, watching the animation,
  using your own input, running many projects at once, and solving common problems.
* It lists the exact command for **every** project and version. When a version is added, all three files are renewed.
* Steps are included only where they apply: the projects are tested solutions, not programs that ask for input.
* **Every version also has its own step-by-step guide, in three formats with the same content**: `HOW_TO_RUN.md`, `HOW_TO_RUN.html` and
  `HOW_TO_RUN.pdf`. It uses the exact commands of that project and shows the output to expect.
* The READMEs link to the guides. The guides of the versions are generated, so they always match the project.

## 6. Generating and checking

| What | Where |
|------|-------|
| C solutions and tests | `tools/solutions/NNNN.c` |
| Statements, explanations and animation traces | `tools/content/NNNN.json` |
| Text of the run guide | `tools/engine/running_template.md` |
| Page of the run guide | `tools/engine/running_template.html` |
| Text and format of the guide of every version | `tools/run_guide.py`, `tools/guide_format.py` |

```bash
python3 tools/generate.py              # rebuild every project with its guides, the indexes, RUNNING.md and RUNNING.html
node tools/make_pdf.js                 # renew RUNNING.pdf (needs Playwright and Google Chrome)
make test                              # test the helpers and every project
node tools/check_animations.js DIR...  # play every step of the animations (needs Playwright)
```

A problem is done when its tests pass, every step of its animations plays without errors, the run guide lists all its versions, and
every version has its `HOW_TO_RUN` guide in all three formats.

## 7. Git

* Commits and pushes carry no AI attribution.
