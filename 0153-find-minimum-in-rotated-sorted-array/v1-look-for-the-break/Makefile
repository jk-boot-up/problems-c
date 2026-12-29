# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_find_minimum_rotated: tests/test_find_minimum_rotated.c src/find_minimum_rotated.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/find_minimum_rotated.c tests/test_find_minimum_rotated.c -lm -o $@

.PHONY: test clean
test: build/test_find_minimum_rotated
	./build/test_find_minimum_rotated

clean:
	rm -rf build
