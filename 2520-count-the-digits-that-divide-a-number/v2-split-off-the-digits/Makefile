# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_digits_that_divide: tests/test_digits_that_divide.c src/digits_that_divide.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/digits_that_divide.c tests/test_digits_that_divide.c -lm -o $@

.PHONY: test clean
test: build/test_digits_that_divide
	./build/test_digits_that_divide

clean:
	rm -rf build
