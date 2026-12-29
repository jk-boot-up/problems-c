# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_merge_trees_diameter: tests/test_merge_trees_diameter.c src/merge_trees_diameter.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/merge_trees_diameter.c tests/test_merge_trees_diameter.c -lm -o $@

.PHONY: test clean
test: build/test_merge_trees_diameter
	./build/test_merge_trees_diameter

clean:
	rm -rf build
