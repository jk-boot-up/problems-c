# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_expression_add_operators: tests/test_expression_add_operators.c src/expression_add_operators.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/expression_add_operators.c tests/test_expression_add_operators.c -lm -o $@

.PHONY: test clean
test: build/test_expression_add_operators
	./build/test_expression_add_operators

clean:
	rm -rf build
