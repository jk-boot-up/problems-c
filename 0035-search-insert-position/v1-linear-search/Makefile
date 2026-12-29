# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_search_insert_position: tests/test_search_insert_position.c src/search_insert_position.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/search_insert_position.c tests/test_search_insert_position.c -lm -o $@

.PHONY: test clean
test: build/test_search_insert_position
	./build/test_search_insert_position

clean:
	rm -rf build
