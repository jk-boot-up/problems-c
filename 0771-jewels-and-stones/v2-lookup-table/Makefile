# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_jewels_and_stones: tests/test_jewels_and_stones.c src/jewels_and_stones.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/jewels_and_stones.c tests/test_jewels_and_stones.c -lm -o $@

.PHONY: test clean
test: build/test_jewels_and_stones
	./build/test_jewels_and_stones

clean:
	rm -rf build
