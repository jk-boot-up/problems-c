# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_vertices_to_reach_all: tests/test_vertices_to_reach_all.c src/vertices_to_reach_all.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/vertices_to_reach_all.c tests/test_vertices_to_reach_all.c -lm -o $@

.PHONY: test clean
test: build/test_vertices_to_reach_all
	./build/test_vertices_to_reach_all

clean:
	rm -rf build
