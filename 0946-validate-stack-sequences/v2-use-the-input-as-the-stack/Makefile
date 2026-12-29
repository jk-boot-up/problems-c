# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_validate_stack_sequences: tests/test_validate_stack_sequences.c src/validate_stack_sequences.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/validate_stack_sequences.c tests/test_validate_stack_sequences.c -lm -o $@

.PHONY: test clean
test: build/test_validate_stack_sequences
	./build/test_validate_stack_sequences

clean:
	rm -rf build
