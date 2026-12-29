# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sequential_digits: tests/test_sequential_digits.c src/sequential_digits.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sequential_digits.c tests/test_sequential_digits.c -lm -o $@

.PHONY: test clean
test: build/test_sequential_digits
	./build/test_sequential_digits

clean:
	rm -rf build
