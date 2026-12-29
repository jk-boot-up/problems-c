# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_repeated_substring_pattern: tests/test_repeated_substring_pattern.c src/repeated_substring_pattern.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/repeated_substring_pattern.c tests/test_repeated_substring_pattern.c -lm -o $@

.PHONY: test clean
test: build/test_repeated_substring_pattern
	./build/test_repeated_substring_pattern

clean:
	rm -rf build
