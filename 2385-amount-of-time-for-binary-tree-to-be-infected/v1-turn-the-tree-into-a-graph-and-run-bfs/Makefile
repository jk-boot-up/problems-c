# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_tree_infection_time: tests/test_tree_infection_time.c src/tree_infection_time.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/tree_infection_time.c tests/test_tree_infection_time.c -lm -o $@

.PHONY: test clean
test: build/test_tree_infection_time
	./build/test_tree_infection_time

clean:
	rm -rf build
