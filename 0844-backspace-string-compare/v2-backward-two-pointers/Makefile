# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_backspace_string_compare: tests/test_backspace_string_compare.c src/backspace_string_compare.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/backspace_string_compare.c tests/test_backspace_string_compare.c -lm -o $@

.PHONY: test clean
test: build/test_backspace_string_compare
	./build/test_backspace_string_compare

clean:
	rm -rf build
