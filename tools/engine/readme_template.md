# LeetCode interview problems in C

__PROBLEMS__ problems and __VARIANTS__ solutions, written in C11 with nothing but the standard library
(one alternative, 468 v1, also uses the POSIX header `regex.h`).
Every solution approach is its own standalone project:

```
0001-two-sum/
├── README.md                      problem statement and an index of the approaches
├── v1-brute-force/                standalone project: simplest approach
│   ├── README.md                  problem statement + this approach
│   ├── HOW_TO_RUN.md, .html, .pdf  how to run this project, step by step
│   ├── Makefile
│   ├── src/                       C solution, and the helpers it uses
│   ├── tests/                     tests, with a tiny test framework
│   └── animation/index.html       narrated, animated walkthrough
└── v2-one-pass-hash-map/          standalone project: the next, more efficient approach (up to v5)
```

C has no built-in containers, so the hash table, heap, growable array and string buffer are written from scratch
(`tools/helpers/`). A project that needs one carries its own copy.

Each `animation/index.html` is self-contained and works offline:

* **Problem** tab: statement, examples, key idea and approach.
* **Walkthrough** tab: several scenarios animated step by step; each step is read aloud with the browser's Web Speech API.
* **Complexity** tab: time and space complexity with a growth chart, compared across the problem's approaches.
* Light / Medium / Dark themes, keyboard shortcuts, and links between approaches.

Open [`index.html`](index.html) in a browser for a searchable index of every problem, approach and animation.

## Build and test

**Step-by-step guide for every project and version:** [HTML](RUNNING.html) · [PDF](RUNNING.pdf) · [Markdown](RUNNING.md)

Every version also has its own guide in the same three formats, `HOW_TO_RUN`, with its exact commands and the output to expect.

```bash
cd 0001-two-sum/v2-one-pass-hash-map && make test   # one standalone project
make test P=1                                       # one problem, all approaches (from this folder)
make test                                           # everything, in parallel, and the shared helpers
```

It needs `make`, a C11 compiler (GCC or Clang) and, for the last two commands, Python 3. Tests run with the address and
undefined-behaviour sanitizers and fail if a solution leaks memory.

## Regenerating

The rules for the collection are in [`SPEC.md`](SPEC.md).

The project folders are generated; edit the sources in `tools/` instead.

| What | Where |
|------|-------|
| C solutions and tests, one bundle per problem | `tools/solutions/NNNN.c` |
| Statements, explanations and animation traces | `tools/content/NNNN.json` |
| Hash table, heap, vectors, list and tree nodes | `tools/helpers/` |
| Animation player and themes | `tools/engine/` |

```bash
python3 tools/generate.py              # rebuild every project, both indexes and the run guide
python3 tools/generate.py 1 146        # rebuild some of them
node tools/make_pdf.js                 # renew RUNNING.pdf (needs Playwright and Google Chrome)
node tools/check_animations.js DIR...  # play every step of the animations (needs Playwright)
```

## Problems in the best order for learning

Work through the stages from top to bottom: each one builds on those before it. Within a stage, problems go from easy to
hard, and the ones asked by the most companies come first. *Companies* is the number of companies known to ask the problem.
__TABLE__
