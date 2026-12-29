# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_product_except_self: tests/test_product_except_self.c src/product_except_self.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/product_except_self.c tests/test_product_except_self.c -lm -o $@

.PHONY: test clean
test: build/test_product_except_self
	./build/test_product_except_self

clean:
	rm -rf build
