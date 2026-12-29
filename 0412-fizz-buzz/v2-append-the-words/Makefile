# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_fizz_buzz: tests/test_fizz_buzz.c src/fizz_buzz.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/fizz_buzz.c tests/test_fizz_buzz.c -lm -o $@

.PHONY: test clean
test: build/test_fizz_buzz
	./build/test_fizz_buzz

clean:
	rm -rf build
