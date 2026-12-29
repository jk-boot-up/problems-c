# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_shortest_subarray_at_least_k: tests/test_shortest_subarray_at_least_k.c src/shortest_subarray_at_least_k.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/shortest_subarray_at_least_k.c tests/test_shortest_subarray_at_least_k.c -lm -o $@

.PHONY: test clean
test: build/test_shortest_subarray_at_least_k
	./build/test_shortest_subarray_at_least_k

clean:
	rm -rf build
