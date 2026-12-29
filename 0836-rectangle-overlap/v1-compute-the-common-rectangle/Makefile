# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_rectangle_overlap: tests/test_rectangle_overlap.c src/rectangle_overlap.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/rectangle_overlap.c tests/test_rectangle_overlap.c -lm -o $@

.PHONY: test clean
test: build/test_rectangle_overlap
	./build/test_rectangle_overlap

clean:
	rm -rf build
