# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_largest_rectangle_histogram: tests/test_largest_rectangle_histogram.c src/largest_rectangle_histogram.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/largest_rectangle_histogram.c tests/test_largest_rectangle_histogram.c -lm -o $@

.PHONY: test clean
test: build/test_largest_rectangle_histogram
	./build/test_largest_rectangle_histogram

clean:
	rm -rf build
