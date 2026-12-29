# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_bst_from_preorder: tests/test_bst_from_preorder.c src/bst_from_preorder.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/bst_from_preorder.c tests/test_bst_from_preorder.c -lm -o $@

.PHONY: test clean
test: build/test_bst_from_preorder
	./build/test_bst_from_preorder

clean:
	rm -rf build
