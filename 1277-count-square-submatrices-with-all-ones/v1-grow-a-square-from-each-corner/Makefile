# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_count_square_submatrices: tests/test_count_square_submatrices.c src/count_square_submatrices.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/count_square_submatrices.c tests/test_count_square_submatrices.c -lm -o $@

.PHONY: test clean
test: build/test_count_square_submatrices
	./build/test_count_square_submatrices

clean:
	rm -rf build
