# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_ways_to_split: tests/test_ways_to_split.c src/ways_to_split.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/ways_to_split.c tests/test_ways_to_split.c -lm -o $@

.PHONY: test clean
test: build/test_ways_to_split
	./build/test_ways_to_split

clean:
	rm -rf build
