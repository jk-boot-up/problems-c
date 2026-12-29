# How to run the C projects, step by step

This collection has __PROBLEMS__ problems and __VARIANTS__ projects: one for every version (v1, v2, …) of a problem.
All of them are run in the same way, so the steps below work for each one. The [last section](#every-project-and-version)
lists the exact command for every project and version.

This guide exists as [HTML](RUNNING.html), [PDF](RUNNING.pdf) and [Markdown](RUNNING.md).

## 1. Install the tools

You need `make` and a C11 compiler (GCC or Clang). Running several projects at once also needs Python 3.
The animations need only a web browser.
All projects were tested on macOS with Clang and on Ubuntu 24.04 with GCC.

**macOS**

```bash
xcode-select --install
```

**Ubuntu or Debian**

```bash
sudo apt update
sudo apt install build-essential git python3
```

**Windows**

Use WSL (Windows Subsystem for Linux). Run this in PowerShell as administrator, restart if asked, then open Ubuntu and
follow the Ubuntu steps. The projects are not made for the Microsoft compiler. WSL itself was not tested.

```powershell
wsl --install
```

Check that everything is there:

```bash
cc --version
make --version
python3 --version
```

## 2. Get the code

```bash
git clone https://github.com/jk-boot-up/problems-c.git
cd problems-c
```

## 3. Find a project

Every problem has a folder with its four-digit LeetCode number, and every version has a folder inside it:

```
0001-two-sum/
├── v1-brute-force/          version 1: the simplest approach
└── v2-one-pass-hash-map/    version 2: a more efficient approach
```

Open `index.html` in a browser to search by number, title, topic or approach. To list the versions of one problem in the
terminal:

```bash
ls -d 0001-*/v*
```

## 4. Run one version

1. Go to the folder of the version:

```bash
cd 0001-two-sum/v2-one-pass-hash-map
```

2. Build it and run its tests:

```bash
make test
```

3. Read the result. First come the build and run commands, then one line for each test:

```
./build/test_two_sum
PASS example1
PASS example2
PASS duplicates
```

`PASS` means that the test succeeded. After `FAIL`, the lines above it show the file, the line and the wrong value.

4. Remove the build files when you are done, and go back:

```bash
make clean
cd ../..
```

To run another version, use its folder in step 1. The projects are solutions with tests, not programs that ask for input;
step 6 shows how to call one with your own values.

## 5. Watch the animation

Open `animation/index.html` of the version in a browser. No server or internet connection is needed.

```bash
open 0001-two-sum/v2-one-pass-hash-map/animation/index.html        # macOS
xdg-open 0001-two-sum/v2-one-pass-hash-map/animation/index.html    # Linux
```

1. Choose the **Walkthrough** tab.
2. Pick a scenario.
3. Press **Play**, or use the arrow keys to go step by step.
4. Turn the voice on or off with the **Narration** button or the `N` key.

## 6. Run a solution with your own input

1. Look at the header in `src/`. It declares the functions and says who frees the result.
2. Go to the folder of the version, and write a small program there, for example `try.c`:

```c
#include <stdio.h>
#include "two_sum.h"

int main(void) {
    int nums[] = {4, 9, 3, 6}, out[2];
    two_sum(nums, 4, 10, out);
    printf("%d %d\n", out[0], out[1]);
    return 0;
}
```

3. Build it together with the solution, and run it. It prints `0 3`, because 4 + 6 = 10.

```bash
cc -std=c11 -D_XOPEN_SOURCE=700 -Isrc src/*.c try.c -lm -o try
./try
```

Keep your own files outside the project folders if you use `tools/generate.py`: it deletes and recreates them.

## 7. Run many projects at once

Run these commands in the main folder of the collection:

```bash
make test P=1        # every version of problem 1
make test            # the shared helpers and all projects
make test JOBS=4     # the same with 4 projects at a time
make clean           # remove all build files
```

Only failures are shown in full; the last line counts the projects that pass. All projects together took about 18 minutes
on a Mac, partly because macOS checks every new program when it starts for the first time.

## 8. If something goes wrong

| Message or problem | What to do |
|--------------------|------------|
| `cc: command not found` or `make: command not found` | Install the tools from step 1 |
| `No rule to make target 'test'` | You are not in the folder of a version; see step 4 |
| The compiler does not know `-fsanitize` | Run `make clean`, then `make test SANITIZE=` to build without the sanitizers |
| `heap block(s) leaked` | The code did not free memory that it had allocated |
| The animation has no sound | Press **Play** once, check the **Narration** button, and try another browser |
| You want to use another compiler | Run `make clean`, then `make test CC=gcc` or `make test CC=clang` |

To look into a failing test with a debugger, build it with `make test`, then start `lldb build/test_two_sum` (macOS) or
`gdb build/test_two_sum` (Linux).

## Every project and version

Run each command in the main folder of the collection. The brackets keep your terminal in that folder.

__PROJECTS__
