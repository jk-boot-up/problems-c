# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_count_patterns_in_word: tests/test_count_patterns_in_word.c src/count_patterns_in_word.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/count_patterns_in_word.c tests/test_count_patterns_in_word.c -lm -o $@

.PHONY: test clean
test: build/test_count_patterns_in_word
	./build/test_count_patterns_in_word

clean:
	rm -rf build
