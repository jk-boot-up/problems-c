# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_open_the_lock: tests/test_open_the_lock.c src/open_the_lock.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/open_the_lock.c tests/test_open_the_lock.c -lm -o $@

.PHONY: test clean
test: build/test_open_the_lock
	./build/test_open_the_lock

clean:
	rm -rf build
