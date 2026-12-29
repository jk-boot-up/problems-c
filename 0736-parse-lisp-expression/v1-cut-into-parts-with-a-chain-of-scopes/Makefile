# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_lisp_expression: tests/test_lisp_expression.c src/lisp_expression.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/lisp_expression.c tests/test_lisp_expression.c -lm -o $@

.PHONY: test clean
test: build/test_lisp_expression
	./build/test_lisp_expression

clean:
	rm -rf build
