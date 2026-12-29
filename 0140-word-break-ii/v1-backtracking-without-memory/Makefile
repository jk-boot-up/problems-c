# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_word_break_ii: tests/test_word_break_ii.c src/word_break_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/word_break_ii.c tests/test_word_break_ii.c -lm -o $@

.PHONY: test clean
test: build/test_word_break_ii
	./build/test_word_break_ii

clean:
	rm -rf build
