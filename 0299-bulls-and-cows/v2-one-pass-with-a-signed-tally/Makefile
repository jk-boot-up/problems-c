# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_bulls_and_cows: tests/test_bulls_and_cows.c src/bulls_and_cows.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/bulls_and_cows.c tests/test_bulls_and_cows.c -lm -o $@

.PHONY: test clean
test: build/test_bulls_and_cows
	./build/test_bulls_and_cows

clean:
	rm -rf build
