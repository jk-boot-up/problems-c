# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_longest_repeating_replacement: tests/test_longest_repeating_replacement.c src/longest_repeating_replacement.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/longest_repeating_replacement.c tests/test_longest_repeating_replacement.c -lm -o $@

.PHONY: test clean
test: build/test_longest_repeating_replacement
	./build/test_longest_repeating_replacement

clean:
	rm -rf build
