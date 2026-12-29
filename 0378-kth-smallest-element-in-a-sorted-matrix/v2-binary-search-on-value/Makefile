# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_kth_smallest_in_matrix: tests/test_kth_smallest_in_matrix.c src/kth_smallest_in_matrix.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/kth_smallest_in_matrix.c tests/test_kth_smallest_in_matrix.c -lm -o $@

.PHONY: test clean
test: build/test_kth_smallest_in_matrix
	./build/test_kth_smallest_in_matrix

clean:
	rm -rf build
