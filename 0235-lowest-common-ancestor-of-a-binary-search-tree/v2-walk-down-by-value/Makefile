# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_lowest_common_ancestor_bst: tests/test_lowest_common_ancestor_bst.c src/lowest_common_ancestor_bst.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/lowest_common_ancestor_bst.c tests/test_lowest_common_ancestor_bst.c -lm -o $@

.PHONY: test clean
test: build/test_lowest_common_ancestor_bst
	./build/test_lowest_common_ancestor_bst

clean:
	rm -rf build
