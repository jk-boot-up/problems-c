# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_valid_palindrome_ii: tests/test_valid_palindrome_ii.c src/valid_palindrome_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/valid_palindrome_ii.c tests/test_valid_palindrome_ii.c -lm -o $@

.PHONY: test clean
test: build/test_valid_palindrome_ii
	./build/test_valid_palindrome_ii

clean:
	rm -rf build
