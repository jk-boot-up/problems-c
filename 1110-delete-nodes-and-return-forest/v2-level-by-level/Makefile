# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_delete_nodes_forest: tests/test_delete_nodes_forest.c src/delete_nodes_forest.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/delete_nodes_forest.c tests/test_delete_nodes_forest.c -lm -o $@

.PHONY: test clean
test: build/test_delete_nodes_forest
	./build/test_delete_nodes_forest

clean:
	rm -rf build
