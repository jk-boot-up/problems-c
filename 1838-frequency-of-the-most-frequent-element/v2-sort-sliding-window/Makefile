# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_most_frequent_after_increments: tests/test_most_frequent_after_increments.c src/most_frequent_after_increments.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/most_frequent_after_increments.c tests/test_most_frequent_after_increments.c -lm -o $@

.PHONY: test clean
test: build/test_most_frequent_after_increments
	./build/test_most_frequent_after_increments

clean:
	rm -rf build
