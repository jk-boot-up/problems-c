# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_copy_random_list: tests/test_copy_random_list.c src/copy_random_list.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/copy_random_list.c tests/test_copy_random_list.c -lm -o $@

.PHONY: test clean
test: build/test_copy_random_list
	./build/test_copy_random_list

clean:
	rm -rf build
