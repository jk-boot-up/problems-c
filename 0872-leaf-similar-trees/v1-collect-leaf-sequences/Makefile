# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_leaf_similar_trees: tests/test_leaf_similar_trees.c src/leaf_similar_trees.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/leaf_similar_trees.c tests/test_leaf_similar_trees.c -lm -o $@

.PHONY: test clean
test: build/test_leaf_similar_trees
	./build/test_leaf_similar_trees

clean:
	rm -rf build
