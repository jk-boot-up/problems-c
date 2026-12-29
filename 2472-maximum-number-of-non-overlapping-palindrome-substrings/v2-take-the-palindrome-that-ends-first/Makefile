# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_non_overlapping_palindromes: tests/test_non_overlapping_palindromes.c src/non_overlapping_palindromes.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/non_overlapping_palindromes.c tests/test_non_overlapping_palindromes.c -lm -o $@

.PHONY: test clean
test: build/test_non_overlapping_palindromes
	./build/test_non_overlapping_palindromes

clean:
	rm -rf build
