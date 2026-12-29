# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_equations_possible: tests/test_equations_possible.c src/equations_possible.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/equations_possible.c tests/test_equations_possible.c -lm -o $@

.PHONY: test clean
test: build/test_equations_possible
	./build/test_equations_possible

clean:
	rm -rf build
