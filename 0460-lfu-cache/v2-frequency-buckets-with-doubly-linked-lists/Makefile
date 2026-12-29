# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_lfu_cache: tests/test_lfu_cache.c src/lfu_cache.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/lfu_cache.c tests/test_lfu_cache.c -lm -o $@

.PHONY: test clean
test: build/test_lfu_cache
	./build/test_lfu_cache

clean:
	rm -rf build
