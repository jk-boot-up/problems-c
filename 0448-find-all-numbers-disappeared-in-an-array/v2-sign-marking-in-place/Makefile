# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_find_disappeared_numbers: tests/test_find_disappeared_numbers.c src/find_disappeared_numbers.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/find_disappeared_numbers.c tests/test_find_disappeared_numbers.c -lm -o $@

.PHONY: test clean
test: build/test_find_disappeared_numbers
	./build/test_find_disappeared_numbers

clean:
	rm -rf build
