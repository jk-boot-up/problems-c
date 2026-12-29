# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_roman_to_integer: tests/test_roman_to_integer.c src/roman_to_integer.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/roman_to_integer.c tests/test_roman_to_integer.c -lm -o $@

.PHONY: test clean
test: build/test_roman_to_integer
	./build/test_roman_to_integer

clean:
	rm -rf build
