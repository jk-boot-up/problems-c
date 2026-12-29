# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_least_unique_integers: tests/test_least_unique_integers.c src/least_unique_integers.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/least_unique_integers.c tests/test_least_unique_integers.c -lm -o $@

.PHONY: test clean
test: build/test_least_unique_integers
	./build/test_least_unique_integers

clean:
	rm -rf build
