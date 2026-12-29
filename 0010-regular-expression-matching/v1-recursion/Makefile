# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_regular_expression_matching: tests/test_regular_expression_matching.c src/regular_expression_matching.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/regular_expression_matching.c tests/test_regular_expression_matching.c -lm -o $@

.PHONY: test clean
test: build/test_regular_expression_matching
	./build/test_regular_expression_matching

clean:
	rm -rf build
