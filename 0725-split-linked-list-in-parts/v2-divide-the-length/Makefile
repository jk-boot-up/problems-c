# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_split_list_to_parts: tests/test_split_list_to_parts.c src/split_list_to_parts.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/split_list_to_parts.c tests/test_split_list_to_parts.c -lm -o $@

.PHONY: test clean
test: build/test_split_list_to_parts
	./build/test_split_list_to_parts

clean:
	rm -rf build
