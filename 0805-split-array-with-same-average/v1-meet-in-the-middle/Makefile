# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_split_same_average: tests/test_split_same_average.c src/split_same_average.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/split_same_average.c tests/test_split_same_average.c -lm -o $@

.PHONY: test clean
test: build/test_split_same_average
	./build/test_split_same_average

clean:
	rm -rf build
