# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_reverse_even_length_groups: tests/test_reverse_even_length_groups.c src/reverse_even_length_groups.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/reverse_even_length_groups.c tests/test_reverse_even_length_groups.c -lm -o $@

.PHONY: test clean
test: build/test_reverse_even_length_groups
	./build/test_reverse_even_length_groups

clean:
	rm -rf build
