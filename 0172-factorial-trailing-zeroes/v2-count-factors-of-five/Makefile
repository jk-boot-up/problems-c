# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_factorial_trailing_zeroes: tests/test_factorial_trailing_zeroes.c src/factorial_trailing_zeroes.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/factorial_trailing_zeroes.c tests/test_factorial_trailing_zeroes.c -lm -o $@

.PHONY: test clean
test: build/test_factorial_trailing_zeroes
	./build/test_factorial_trailing_zeroes

clean:
	rm -rf build
