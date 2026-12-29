# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_longest_common_prefix_of_numbers: tests/test_longest_common_prefix_of_numbers.c src/longest_common_prefix_of_numbers.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/longest_common_prefix_of_numbers.c tests/test_longest_common_prefix_of_numbers.c -lm -o $@

.PHONY: test clean
test: build/test_longest_common_prefix_of_numbers
	./build/test_longest_common_prefix_of_numbers

clean:
	rm -rf build
