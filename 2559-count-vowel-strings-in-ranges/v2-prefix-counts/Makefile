# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_vowel_strings_in_ranges: tests/test_vowel_strings_in_ranges.c src/vowel_strings_in_ranges.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/vowel_strings_in_ranges.c tests/test_vowel_strings_in_ranges.c -lm -o $@

.PHONY: test clean
test: build/test_vowel_strings_in_ranges
	./build/test_vowel_strings_in_ranges

clean:
	rm -rf build
