# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_words_from_characters: tests/test_words_from_characters.c src/words_from_characters.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/words_from_characters.c tests/test_words_from_characters.c -lm -o $@

.PHONY: test clean
test: build/test_words_from_characters
	./build/test_words_from_characters

clean:
	rm -rf build
