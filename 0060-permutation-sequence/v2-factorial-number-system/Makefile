# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_permutation_sequence: tests/test_permutation_sequence.c src/permutation_sequence.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/permutation_sequence.c tests/test_permutation_sequence.c -lm -o $@

.PHONY: test clean
test: build/test_permutation_sequence
	./build/test_permutation_sequence

clean:
	rm -rf build
