# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_maximum_or_subsets: tests/test_maximum_or_subsets.c src/maximum_or_subsets.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/maximum_or_subsets.c tests/test_maximum_or_subsets.c -lm -o $@

.PHONY: test clean
test: build/test_maximum_or_subsets
	./build/test_maximum_or_subsets

clean:
	rm -rf build
