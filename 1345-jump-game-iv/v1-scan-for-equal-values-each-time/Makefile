# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_jump_to_equal_values: tests/test_jump_to_equal_values.c src/jump_to_equal_values.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/jump_to_equal_values.c tests/test_jump_to_equal_values.c -lm -o $@

.PHONY: test clean
test: build/test_jump_to_equal_values
	./build/test_jump_to_equal_values

clean:
	rm -rf build
