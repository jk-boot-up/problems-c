# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_level_order_traversal: tests/test_level_order_traversal.c src/level_order_traversal.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/level_order_traversal.c tests/test_level_order_traversal.c -lm -o $@

.PHONY: test clean
test: build/test_level_order_traversal
	./build/test_level_order_traversal

clean:
	rm -rf build
