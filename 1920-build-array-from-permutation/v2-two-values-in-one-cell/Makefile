# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_array_from_permutation: tests/test_array_from_permutation.c src/array_from_permutation.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/array_from_permutation.c tests/test_array_from_permutation.c -lm -o $@

.PHONY: test clean
test: build/test_array_from_permutation
	./build/test_array_from_permutation

clean:
	rm -rf build
