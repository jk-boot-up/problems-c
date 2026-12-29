# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_parentheses_can_be_valid: tests/test_parentheses_can_be_valid.c src/parentheses_can_be_valid.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/parentheses_can_be_valid.c tests/test_parentheses_can_be_valid.c -lm -o $@

.PHONY: test clean
test: build/test_parentheses_can_be_valid
	./build/test_parentheses_can_be_valid

clean:
	rm -rf build
