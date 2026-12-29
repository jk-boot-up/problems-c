# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_binary_watch: tests/test_binary_watch.c src/binary_watch.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/binary_watch.c tests/test_binary_watch.c -lm -o $@

.PHONY: test clean
test: build/test_binary_watch
	./build/test_binary_watch

clean:
	rm -rf build
