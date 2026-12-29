# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_even_number_of_digits: tests/test_even_number_of_digits.c src/even_number_of_digits.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/even_number_of_digits.c tests/test_even_number_of_digits.c -lm -o $@

.PHONY: test clean
test: build/test_even_number_of_digits
	./build/test_even_number_of_digits

clean:
	rm -rf build
