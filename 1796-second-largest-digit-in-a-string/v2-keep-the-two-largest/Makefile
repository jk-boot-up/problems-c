# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_second_largest_digit: tests/test_second_largest_digit.c src/second_largest_digit.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/second_largest_digit.c tests/test_second_largest_digit.c -lm -o $@

.PHONY: test clean
test: build/test_second_largest_digit
	./build/test_second_largest_digit

clean:
	rm -rf build
