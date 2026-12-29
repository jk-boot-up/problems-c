# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_decode_ways: tests/test_decode_ways.c src/decode_ways.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/decode_ways.c tests/test_decode_ways.c -lm -o $@

.PHONY: test clean
test: build/test_decode_ways
	./build/test_decode_ways

clean:
	rm -rf build
