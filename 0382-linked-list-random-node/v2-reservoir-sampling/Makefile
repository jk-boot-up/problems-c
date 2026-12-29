# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_linked_list_random_node: tests/test_linked_list_random_node.c src/linked_list_random_node.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/linked_list_random_node.c tests/test_linked_list_random_node.c -lm -o $@

.PHONY: test clean
test: build/test_linked_list_random_node
	./build/test_linked_list_random_node

clean:
	rm -rf build
