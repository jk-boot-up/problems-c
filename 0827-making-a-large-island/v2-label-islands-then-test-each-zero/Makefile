# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_making_a_large_island: tests/test_making_a_large_island.c src/making_a_large_island.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/making_a_large_island.c tests/test_making_a_large_island.c -lm -o $@

.PHONY: test clean
test: build/test_making_a_large_island
	./build/test_making_a_large_island

clean:
	rm -rf build
