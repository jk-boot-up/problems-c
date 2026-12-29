# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_last_stone_weight: tests/test_last_stone_weight.c src/last_stone_weight.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/last_stone_weight.c tests/test_last_stone_weight.c -lm -o $@

.PHONY: test clean
test: build/test_last_stone_weight
	./build/test_last_stone_weight

clean:
	rm -rf build
