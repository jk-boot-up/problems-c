# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_evaluate_division: tests/test_evaluate_division.c src/evaluate_division.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/evaluate_division.c tests/test_evaluate_division.c -lm -o $@

.PHONY: test clean
test: build/test_evaluate_division
	./build/test_evaluate_division

clean:
	rm -rf build
