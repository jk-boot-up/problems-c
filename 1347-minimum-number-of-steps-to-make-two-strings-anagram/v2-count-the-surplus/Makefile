# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_min_steps_anagram: tests/test_min_steps_anagram.c src/min_steps_anagram.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/min_steps_anagram.c tests/test_min_steps_anagram.c -lm -o $@

.PHONY: test clean
test: build/test_min_steps_anagram
	./build/test_min_steps_anagram

clean:
	rm -rf build
