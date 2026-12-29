# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_find_if_path_exists: tests/test_find_if_path_exists.c src/find_if_path_exists.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/find_if_path_exists.c tests/test_find_if_path_exists.c -lm -o $@

.PHONY: test clean
test: build/test_find_if_path_exists
	./build/test_find_if_path_exists

clean:
	rm -rf build
