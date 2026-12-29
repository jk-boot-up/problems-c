# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_pascals_triangle_ii: tests/test_pascals_triangle_ii.c src/pascals_triangle_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/pascals_triangle_ii.c tests/test_pascals_triangle_ii.c -lm -o $@

.PHONY: test clean
test: build/test_pascals_triangle_ii
	./build/test_pascals_triangle_ii

clean:
	rm -rf build
