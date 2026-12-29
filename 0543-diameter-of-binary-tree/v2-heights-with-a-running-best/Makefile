# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_diameter_of_binary_tree: tests/test_diameter_of_binary_tree.c src/diameter_of_binary_tree.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/diameter_of_binary_tree.c tests/test_diameter_of_binary_tree.c -lm -o $@

.PHONY: test clean
test: build/test_diameter_of_binary_tree
	./build/test_diameter_of_binary_tree

clean:
	rm -rf build
