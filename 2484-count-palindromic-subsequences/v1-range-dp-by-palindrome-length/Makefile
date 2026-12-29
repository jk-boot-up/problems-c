# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_count_palindromic_subsequences: tests/test_count_palindromic_subsequences.c src/count_palindromic_subsequences.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/count_palindromic_subsequences.c tests/test_count_palindromic_subsequences.c -lm -o $@

.PHONY: test clean
test: build/test_count_palindromic_subsequences
	./build/test_count_palindromic_subsequences

clean:
	rm -rf build
