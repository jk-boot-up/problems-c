# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_n_queens_ii: tests/test_n_queens_ii.c src/n_queens_ii.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/n_queens_ii.c tests/test_n_queens_ii.c -lm -o $@

.PHONY: test clean
test: build/test_n_queens_ii
	./build/test_n_queens_ii

clean:
	rm -rf build
