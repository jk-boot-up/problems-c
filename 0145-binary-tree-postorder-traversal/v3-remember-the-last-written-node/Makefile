# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_postorder_traversal: tests/test_postorder_traversal.c src/postorder_traversal.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/postorder_traversal.c tests/test_postorder_traversal.c -lm -o $@

.PHONY: test clean
test: build/test_postorder_traversal
	./build/test_postorder_traversal

clean:
	rm -rf build
