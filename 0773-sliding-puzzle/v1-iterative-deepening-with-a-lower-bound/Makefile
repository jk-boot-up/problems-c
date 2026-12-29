# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sliding_puzzle: tests/test_sliding_puzzle.c src/sliding_puzzle.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sliding_puzzle.c tests/test_sliding_puzzle.c -lm -o $@

.PHONY: test clean
test: build/test_sliding_puzzle
	./build/test_sliding_puzzle

clean:
	rm -rf build
