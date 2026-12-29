# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_rotate_list: tests/test_rotate_list.c src/rotate_list.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/rotate_list.c tests/test_rotate_list.c -lm -o $@

.PHONY: test clean
test: build/test_rotate_list
	./build/test_rotate_list

clean:
	rm -rf build
