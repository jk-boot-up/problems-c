# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_shortest_path_all_keys: tests/test_shortest_path_all_keys.c src/shortest_path_all_keys.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/shortest_path_all_keys.c tests/test_shortest_path_all_keys.c -lm -o $@

.PHONY: test clean
test: build/test_shortest_path_all_keys
	./build/test_shortest_path_all_keys

clean:
	rm -rf build
