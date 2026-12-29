# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_balance_double_parentheses: tests/test_balance_double_parentheses.c src/balance_double_parentheses.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/balance_double_parentheses.c tests/test_balance_double_parentheses.c -lm -o $@

.PHONY: test clean
test: build/test_balance_double_parentheses
	./build/test_balance_double_parentheses

clean:
	rm -rf build
