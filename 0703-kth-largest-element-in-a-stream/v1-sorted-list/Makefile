# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_kth_largest_in_stream: tests/test_kth_largest_in_stream.c src/kth_largest_in_stream.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/kth_largest_in_stream.c tests/test_kth_largest_in_stream.c -lm -o $@

.PHONY: test clean
test: build/test_kth_largest_in_stream
	./build/test_kth_largest_in_stream

clean:
	rm -rf build
