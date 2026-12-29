# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_average_of_subtree: tests/test_average_of_subtree.c src/average_of_subtree.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/average_of_subtree.c tests/test_average_of_subtree.c -lm -o $@

.PHONY: test clean
test: build/test_average_of_subtree
	./build/test_average_of_subtree

clean:
	rm -rf build
