# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_left_right_differences: tests/test_left_right_differences.c src/left_right_differences.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/left_right_differences.c tests/test_left_right_differences.c -lm -o $@

.PHONY: test clean
test: build/test_left_right_differences
	./build/test_left_right_differences

clean:
	rm -rf build
