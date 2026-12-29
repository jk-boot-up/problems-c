# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sort_array_by_parity: tests/test_sort_array_by_parity.c src/sort_array_by_parity.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sort_array_by_parity.c tests/test_sort_array_by_parity.c -lm -o $@

.PHONY: test clean
test: build/test_sort_array_by_parity
	./build/test_sort_array_by_parity

clean:
	rm -rf build
