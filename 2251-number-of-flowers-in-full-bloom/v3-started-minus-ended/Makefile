# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_flowers_in_full_bloom: tests/test_flowers_in_full_bloom.c src/flowers_in_full_bloom.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/flowers_in_full_bloom.c tests/test_flowers_in_full_bloom.c -lm -o $@

.PHONY: test clean
test: build/test_flowers_in_full_bloom
	./build/test_flowers_in_full_bloom

clean:
	rm -rf build
