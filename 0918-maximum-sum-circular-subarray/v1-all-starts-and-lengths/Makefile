# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_maximum_circular_subarray: tests/test_maximum_circular_subarray.c src/maximum_circular_subarray.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/maximum_circular_subarray.c tests/test_maximum_circular_subarray.c -lm -o $@

.PHONY: test clean
test: build/test_maximum_circular_subarray
	./build/test_maximum_circular_subarray

clean:
	rm -rf build
