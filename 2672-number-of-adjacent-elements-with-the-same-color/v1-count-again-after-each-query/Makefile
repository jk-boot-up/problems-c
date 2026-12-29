# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_adjacent_same_color: tests/test_adjacent_same_color.c src/adjacent_same_color.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/adjacent_same_color.c tests/test_adjacent_same_color.c -lm -o $@

.PHONY: test clean
test: build/test_adjacent_same_color
	./build/test_adjacent_same_color

clean:
	rm -rf build
