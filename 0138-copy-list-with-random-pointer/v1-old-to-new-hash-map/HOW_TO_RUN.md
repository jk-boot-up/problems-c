# How to run: 138. Copy List with Random Pointer

**Version:** v1, Old-to-new hash map

This folder is a complete project of its own. Follow the steps from top to bottom; steps 5 to 7 are optional.

## Step 1: Check the tools

You need a C11 compiler (GCC or Clang) and `make`. Nothing else has to be installed.

* **macOS:** `xcode-select --install`
* **Ubuntu / Debian:** `sudo apt install build-essential`
* **Windows:** run `wsl --install` once, open Ubuntu, and continue there as on Ubuntu.

Check that both are available:

```bash
cc --version
make --version
```

## Step 2: Open the project folder

Get the collection once, if you do not have it yet:

```bash
git clone https://github.com/jk-boot-up/problems-c.git
cd problems-c
```

From the main folder of the collection, go to this project:

```bash
cd 0138-copy-list-with-random-pointer
cd v1-old-to-new-hash-map
```

## Step 3: Build and run the tests

```bash
make test
```

The first run shows the compiler command. After it, you should see:

```text
./build/test_copy_random_list
PASS deep_copy
PASS empty
```

The tests run with the address and undefined behaviour sanitizers, and fail if the solution leaks memory.

## Step 4: Watch the animation

Open `animation/index.html` in a browser, by double click or with one of these commands:

```bash
open animation/index.html        # macOS
xdg-open animation/index.html    # Linux
explorer.exe animation           # Windows (WSL): opens the folder
```

Choose the **Walkthrough** tab, pick the scenario and press **Play**. It works offline. Space plays or pauses, the arrow keys go step by step, and N turns the voice on or off.

## Step 5: Try your own input

The header `src/copy_random_list.h` declares the functions and says who frees the results.

* Open `tests/test_copy_random_list.c` and add a test with a new name and your own values.
* Add a line `RUN(new_name);` with that name to `main` at the end of the file.
* Run `make test` again.

The first test of the file shows how it is done:

```c
TEST(deep_copy) {
    Node nodes[5];
    for (int i = 0; i < 5; i++) {
        nodes[i] = (Node){SPEC[i][0], i < 4 ? &nodes[i + 1] : NULL, SPEC[i][1] < 0 ? NULL : &nodes[SPEC[i][1]]};
    }
    Node *copy = copy_random_list(nodes);
    check_list(copy);
    check_list(nodes); /* the original must be restored */
    for (Node *a = nodes, *b = copy; a && b; a = a->next) {
        CHECK(a != b);
        Node *next = b->next;
        free(b);
        b = next;
    }
}
```

## Step 6: Build without make

The compiler alone is enough:

```bash
mkdir -p build
cc -std=c11 -D_XOPEN_SOURCE=700 -O2 -Isrc \
    -include tests/mem_check.h \
    src/copy_random_list.c tests/test_copy_random_list.c \
    -lm -o build/test_copy_random_list
./build/test_copy_random_list
```

Built like this, the tests run without the sanitizers, but they still find memory leaks.

## Step 7: Clean up

This removes the `build` folder:

```bash
make clean
```

## If something does not work

* **`cc: command not found` or `make: command not found`:** install the tools from step 1 and open a new terminal.
* **`No rule to make target 'test'`:** the terminal is in the wrong folder. Go back to step 2.
* **The compiler does not know `-fsanitize`:** run `make clean`, then `make test SANITIZE=` to build without the sanitizers.
* **You want another compiler:** run `make clean`, then for example `make test CC=clang`.
* **A test says `FAIL`:** the lines above it show the file, the line and the wrong value.

How to run many projects at once is explained in `RUNNING.md`, `.html` and `.pdf` in the main folder of the collection.
