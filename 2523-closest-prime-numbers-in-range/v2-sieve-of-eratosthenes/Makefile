# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_closest_primes: tests/test_closest_primes.c src/closest_primes.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/closest_primes.c tests/test_closest_primes.c -lm -o $@

.PHONY: test clean
test: build/test_closest_primes
	./build/test_closest_primes

clean:
	rm -rf build
