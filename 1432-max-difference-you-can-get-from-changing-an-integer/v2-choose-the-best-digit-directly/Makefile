# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_max_difference_digits: tests/test_max_difference_digits.c src/max_difference_digits.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/max_difference_digits.c tests/test_max_difference_digits.c -lm -o $@

.PHONY: test clean
test: build/test_max_difference_digits
	./build/test_max_difference_digits

clean:
	rm -rf build
