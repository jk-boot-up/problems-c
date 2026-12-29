# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_lucky_numbers: tests/test_lucky_numbers.c src/lucky_numbers.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/lucky_numbers.c tests/test_lucky_numbers.c -lm -o $@

.PHONY: test clean
test: build/test_lucky_numbers
	./build/test_lucky_numbers

clean:
	rm -rf build
