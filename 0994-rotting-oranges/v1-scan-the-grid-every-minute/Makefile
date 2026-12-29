# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_rotting_oranges: tests/test_rotting_oranges.c src/rotting_oranges.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/rotting_oranges.c tests/test_rotting_oranges.c -lm -o $@

.PHONY: test clean
test: build/test_rotting_oranges
	./build/test_rotting_oranges

clean:
	rm -rf build
