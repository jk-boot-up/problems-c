# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_partition_k_subsets: tests/test_partition_k_subsets.c src/partition_k_subsets.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/partition_k_subsets.c tests/test_partition_k_subsets.c -lm -o $@

.PHONY: test clean
test: build/test_partition_k_subsets
	./build/test_partition_k_subsets

clean:
	rm -rf build
