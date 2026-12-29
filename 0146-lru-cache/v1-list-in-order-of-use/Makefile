# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_lru_cache: tests/test_lru_cache.c src/lru_cache.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/lru_cache.c tests/test_lru_cache.c -lm -o $@

.PHONY: test clean
test: build/test_lru_cache
	./build/test_lru_cache

clean:
	rm -rf build
