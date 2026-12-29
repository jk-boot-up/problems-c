# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_recent_counter: tests/test_recent_counter.c src/recent_counter.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/recent_counter.c tests/test_recent_counter.c -lm -o $@

.PHONY: test clean
test: build/test_recent_counter
	./build/test_recent_counter

clean:
	rm -rf build
