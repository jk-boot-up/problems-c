"""The step-by-step guide of every project: HOW_TO_RUN.md, .html and .pdf. RUNNING.* in the main folder covers the whole collection."""
import re

REPOSITORY = "https://github.com/jk-boot-up/problems-c.git"


def first_test(source):
    """The first test of a file, if it is short enough to serve as an example."""
    m = re.search(r"^TEST\(\w+\) \{(?:[^\n]*\}$|.*?^\})", source, re.M | re.S)
    return m[0] if m and m[0].count("\n") < 16 else None


def variant_guide(p, v, problem_dir):
    name, test = p["file"], f"test_{p['file']}"
    names = re.findall(r"^TEST\((\w+)\)", p["test"], re.M)
    scenarios = v["trace"].count("A.scenario(")
    blocks = [
        ("h1", f"How to run: {p['num']}. {p['title']}"),
        ("p", f"**Version:** {v['v']}, {v['name']}"),
        ("p", "This folder is a complete project of its own. Follow the steps from top to bottom; steps 5 to 7 are optional."),
        ("h2", "Step 1: Check the tools"),
        ("p", "You need a C11 compiler (GCC or Clang) and `make`. Nothing else has to be installed."),
        ("list", [
            "**macOS:** `xcode-select --install`",
            "**Ubuntu / Debian:** `sudo apt install build-essential`",
            "**Windows:** run `wsl --install` once, open Ubuntu, and continue there as on Ubuntu.",
        ]),
        ("p", "Check that both are available:"),
        ("sh", "cc --version\nmake --version"),
        ("h2", "Step 2: Open the project folder"),
        ("p", "Get the collection once, if you do not have it yet:"),
        ("sh", f"git clone {REPOSITORY}\ncd problems-c"),
        ("p", "From the main folder of the collection, go to this project:"),
        ("sh", f"cd {problem_dir}\ncd {v['dir']}"),
        ("h2", "Step 3: Build and run the tests"),
        ("sh", "make test"),
        ("p", "The first run shows the compiler command. After it, you should see:"),
        ("out", "\n".join([f"./build/{test}"] + [f"PASS {n}" for n in names])),
        ("p", "The tests run with the address and undefined behaviour sanitizers, and fail if the solution leaks memory."),
        ("h2", "Step 4: Watch the animation"),
        ("p", "Open `animation/index.html` in a browser, by double click or with one of these commands:"),
        ("sh", "open animation/index.html        # macOS\nxdg-open animation/index.html    # Linux\nexplorer.exe animation           # Windows (WSL): opens the folder"),
        ("p", f"Choose the **Walkthrough** tab, pick {'one of the ' + str(scenarios) + ' scenarios' if scenarios > 1 else 'the scenario'} and press **Play**. "
              "It works offline. Space plays or pauses, the arrow keys go step by step, and N turns the voice on or off."),
        ("h2", "Step 5: Try your own input"),
        ("p", f"The header `src/{name}.h` declares the functions and says who frees the results."),
        ("list", [
            f"Open `tests/{test}.c` and add a test with a new name and your own values.",
            "Add a line `RUN(new_name);` with that name to `main` at the end of the file.",
            "Run `make test` again.",
        ]),
    ]
    example = first_test(p["test"])
    if example:
        blocks += [("p", "The first test of the file shows how it is done:"), ("c", example)]
    blocks += [
        ("h2", "Step 6: Build without make"),
        ("p", "The compiler alone is enough:"),
        ("sh", f"mkdir -p build\ncc -std=c11 -D_XOPEN_SOURCE=700 -O2 -Isrc \\\n    -include tests/mem_check.h \\\n    src/{name}.c tests/{test}.c \\\n    -lm -o build/{test}\n./build/{test}"),
        ("p", "Built like this, the tests run without the sanitizers, but they still find memory leaks."),
        ("h2", "Step 7: Clean up"),
        ("p", "This removes the `build` folder:"),
        ("sh", "make clean"),
        ("h2", "If something does not work"),
        ("list", [
            "**`cc: command not found` or `make: command not found`:** install the tools from step 1 and open a new terminal.",
            "**`No rule to make target 'test'`:** the terminal is in the wrong folder. Go back to step 2.",
            "**The compiler does not know `-fsanitize`:** run `make clean`, then `make test SANITIZE=` to build without the sanitizers.",
            "**You want another compiler:** run `make clean`, then for example `make test CC=clang`.",
            "**A test says `FAIL`:** the lines above it show the file, the line and the wrong value.",
        ]),
        ("p", "How to run many projects at once is explained in `RUNNING.md`, `.html` and `.pdf` in the main folder of the collection."),
    ]
    return blocks
