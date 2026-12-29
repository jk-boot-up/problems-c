# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_range_bitwise_and: tests/test_range_bitwise_and.c src/range_bitwise_and.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/range_bitwise_and.c tests/test_range_bitwise_and.c -lm -o $@

.PHONY: test clean
test: build/test_range_bitwise_and
	./build/test_range_bitwise_and

clean:
	rm -rf build
