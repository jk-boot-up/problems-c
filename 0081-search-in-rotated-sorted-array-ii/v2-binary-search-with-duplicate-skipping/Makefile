# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_search_rotated_array_ii: tests/test_search_rotated_array_ii.c src/search_rotated_array_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/search_rotated_array_ii.c tests/test_search_rotated_array_ii.c -lm -o $@

.PHONY: test clean
test: build/test_search_rotated_array_ii
	./build/test_search_rotated_array_ii

clean:
	rm -rf build
