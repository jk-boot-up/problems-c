# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_product_minus_sum: tests/test_product_minus_sum.c src/product_minus_sum.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/product_minus_sum.c tests/test_product_minus_sum.c -lm -o $@

.PHONY: test clean
test: build/test_product_minus_sum
	./build/test_product_minus_sum

clean:
	rm -rf build
