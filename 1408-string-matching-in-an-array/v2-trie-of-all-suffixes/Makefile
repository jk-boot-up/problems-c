# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_words_in_words: tests/test_words_in_words.c src/words_in_words.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/words_in_words.c tests/test_words_in_words.c -lm -o $@

.PHONY: test clean
test: build/test_words_in_words
	./build/test_words_in_words

clean:
	rm -rf build
