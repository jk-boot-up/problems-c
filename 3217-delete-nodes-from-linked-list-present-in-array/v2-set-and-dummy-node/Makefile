# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_delete_nodes_in_array: tests/test_delete_nodes_in_array.c src/delete_nodes_in_array.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/delete_nodes_in_array.c tests/test_delete_nodes_in_array.c -lm -o $@

.PHONY: test clean
test: build/test_delete_nodes_in_array
	./build/test_delete_nodes_in_array

clean:
	rm -rf build
