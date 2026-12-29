# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_pairs_divisible_by60: tests/test_pairs_divisible_by60.c src/pairs_divisible_by60.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/pairs_divisible_by60.c tests/test_pairs_divisible_by60.c -lm -o $@

.PHONY: test clean
test: build/test_pairs_divisible_by60
	./build/test_pairs_divisible_by60

clean:
	rm -rf build
