# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_swap_nodes_in_pairs: tests/test_swap_nodes_in_pairs.c src/swap_nodes_in_pairs.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/swap_nodes_in_pairs.c tests/test_swap_nodes_in_pairs.c -lm -o $@

.PHONY: test clean
test: build/test_swap_nodes_in_pairs
	./build/test_swap_nodes_in_pairs

clean:
	rm -rf build
