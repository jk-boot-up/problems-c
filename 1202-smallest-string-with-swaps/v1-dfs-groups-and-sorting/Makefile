# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_smallest_string_with_swaps: tests/test_smallest_string_with_swaps.c src/smallest_string_with_swaps.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/smallest_string_with_swaps.c tests/test_smallest_string_with_swaps.c -lm -o $@

.PHONY: test clean
test: build/test_smallest_string_with_swaps
	./build/test_smallest_string_with_swaps

clean:
	rm -rf build
