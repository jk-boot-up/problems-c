# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_possible_originals: tests/test_possible_originals.c src/possible_originals.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/possible_originals.c tests/test_possible_originals.c -lm -o $@

.PHONY: test clean
test: build/test_possible_originals
	./build/test_possible_originals

clean:
	rm -rf build
