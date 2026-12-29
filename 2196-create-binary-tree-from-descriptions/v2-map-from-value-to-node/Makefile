# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_tree_from_descriptions: tests/test_tree_from_descriptions.c src/tree_from_descriptions.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/tree_from_descriptions.c tests/test_tree_from_descriptions.c -lm -o $@

.PHONY: test clean
test: build/test_tree_from_descriptions
	./build/test_tree_from_descriptions

clean:
	rm -rf build
