# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_arranging_coins: tests/test_arranging_coins.c src/arranging_coins.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/arranging_coins.c tests/test_arranging_coins.c -lm -o $@

.PHONY: test clean
test: build/test_arranging_coins
	./build/test_arranging_coins

clean:
	rm -rf build
