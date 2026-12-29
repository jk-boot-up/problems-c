# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_binary_tree_cameras: tests/test_binary_tree_cameras.c src/binary_tree_cameras.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/binary_tree_cameras.c tests/test_binary_tree_cameras.c -lm -o $@

.PHONY: test clean
test: build/test_binary_tree_cameras
	./build/test_binary_tree_cameras

clean:
	rm -rf build
