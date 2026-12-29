# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_pivot_partition: tests/test_pivot_partition.c src/pivot_partition.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/pivot_partition.c tests/test_pivot_partition.c -lm -o $@

.PHONY: test clean
test: build/test_pivot_partition
	./build/test_pivot_partition

clean:
	rm -rf build
