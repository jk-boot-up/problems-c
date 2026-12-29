# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_largest_rearranged_submatrix: tests/test_largest_rearranged_submatrix.c src/largest_rearranged_submatrix.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/largest_rearranged_submatrix.c tests/test_largest_rearranged_submatrix.c -lm -o $@

.PHONY: test clean
test: build/test_largest_rearranged_submatrix
	./build/test_largest_rearranged_submatrix

clean:
	rm -rf build
