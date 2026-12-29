# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_stock_with_cooldown: tests/test_stock_with_cooldown.c src/stock_with_cooldown.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/stock_with_cooldown.c tests/test_stock_with_cooldown.c -lm -o $@

.PHONY: test clean
test: build/test_stock_with_cooldown
	./build/test_stock_with_cooldown

clean:
	rm -rf build
