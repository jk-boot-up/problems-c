# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_variable_operations: tests/test_variable_operations.c src/variable_operations.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/variable_operations.c tests/test_variable_operations.c -lm -o $@

.PHONY: test clean
test: build/test_variable_operations
	./build/test_variable_operations

clean:
	rm -rf build
