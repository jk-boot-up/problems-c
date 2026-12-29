# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_duplicate_folders: tests/test_duplicate_folders.c src/duplicate_folders.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/duplicate_folders.c tests/test_duplicate_folders.c -lm -o $@

.PHONY: test clean
test: build/test_duplicate_folders
	./build/test_duplicate_folders

clean:
	rm -rf build
