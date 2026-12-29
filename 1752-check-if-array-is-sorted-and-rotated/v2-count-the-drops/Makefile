# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sorted_and_rotated: tests/test_sorted_and_rotated.c src/sorted_and_rotated.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sorted_and_rotated.c tests/test_sorted_and_rotated.c -lm -o $@

.PHONY: test clean
test: build/test_sorted_and_rotated
	./build/test_sorted_and_rotated

clean:
	rm -rf build
