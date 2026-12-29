# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_rand10_from_rand7: tests/test_rand10_from_rand7.c src/rand10_from_rand7.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/rand10_from_rand7.c tests/test_rand10_from_rand7.c -lm -o $@

.PHONY: test clean
test: build/test_rand10_from_rand7
	./build/test_rand10_from_rand7

clean:
	rm -rf build
