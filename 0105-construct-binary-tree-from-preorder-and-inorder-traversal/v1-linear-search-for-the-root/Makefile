# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_build_tree_pre_in: tests/test_build_tree_pre_in.c src/build_tree_pre_in.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/build_tree_pre_in.c tests/test_build_tree_pre_in.c -lm -o $@

.PHONY: test clean
test: build/test_build_tree_pre_in
	./build/test_build_tree_pre_in

clean:
	rm -rf build
