# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_arithmetic_slices: tests/test_arithmetic_slices.c src/arithmetic_slices.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/arithmetic_slices.c tests/test_arithmetic_slices.c -lm -o $@

.PHONY: test clean
test: build/test_arithmetic_slices
	./build/test_arithmetic_slices

clean:
	rm -rf build
