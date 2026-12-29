# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_median_of_two_sorted_arrays: tests/test_median_of_two_sorted_arrays.c src/median_of_two_sorted_arrays.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/median_of_two_sorted_arrays.c tests/test_median_of_two_sorted_arrays.c -lm -o $@

.PHONY: test clean
test: build/test_median_of_two_sorted_arrays
	./build/test_median_of_two_sorted_arrays

clean:
	rm -rf build
