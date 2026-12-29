# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_stock_with_fee: tests/test_stock_with_fee.c src/stock_with_fee.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/stock_with_fee.c tests/test_stock_with_fee.c -lm -o $@

.PHONY: test clean
test: build/test_stock_with_fee
	./build/test_stock_with_fee

clean:
	rm -rf build
