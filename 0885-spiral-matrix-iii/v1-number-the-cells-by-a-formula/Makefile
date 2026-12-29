# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_spiral_walk: tests/test_spiral_walk.c src/spiral_walk.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/spiral_walk.c tests/test_spiral_walk.c -lm -o $@

.PHONY: test clean
test: build/test_spiral_walk
	./build/test_spiral_walk

clean:
	rm -rf build
