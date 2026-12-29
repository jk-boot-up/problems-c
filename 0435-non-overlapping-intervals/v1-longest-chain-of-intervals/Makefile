# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_non_overlapping_intervals: tests/test_non_overlapping_intervals.c src/non_overlapping_intervals.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/non_overlapping_intervals.c tests/test_non_overlapping_intervals.c -lm -o $@

.PHONY: test clean
test: build/test_non_overlapping_intervals
	./build/test_non_overlapping_intervals

clean:
	rm -rf build
