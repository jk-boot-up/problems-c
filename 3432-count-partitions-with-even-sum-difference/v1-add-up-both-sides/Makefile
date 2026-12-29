# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_even_partitions: tests/test_even_partitions.c src/even_partitions.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/even_partitions.c tests/test_even_partitions.c -lm -o $@

.PHONY: test clean
test: build/test_even_partitions
	./build/test_even_partitions

clean:
	rm -rf build
