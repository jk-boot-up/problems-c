# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_deci_binary_partition: tests/test_deci_binary_partition.c src/deci_binary_partition.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/deci_binary_partition.c tests/test_deci_binary_partition.c -lm -o $@

.PHONY: test clean
test: build/test_deci_binary_partition
	./build/test_deci_binary_partition

clean:
	rm -rf build
