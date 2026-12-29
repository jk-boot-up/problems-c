# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_fruits_into_baskets: tests/test_fruits_into_baskets.c src/fruits_into_baskets.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/fruits_into_baskets.c tests/test_fruits_into_baskets.c -lm -o $@

.PHONY: test clean
test: build/test_fruits_into_baskets
	./build/test_fruits_into_baskets

clean:
	rm -rf build
