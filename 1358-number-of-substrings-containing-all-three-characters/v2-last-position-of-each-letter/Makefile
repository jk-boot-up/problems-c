# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_substrings_with_all_three: tests/test_substrings_with_all_three.c src/substrings_with_all_three.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/substrings_with_all_three.c tests/test_substrings_with_all_three.c -lm -o $@

.PHONY: test clean
test: build/test_substrings_with_all_three
	./build/test_substrings_with_all_three

clean:
	rm -rf build
