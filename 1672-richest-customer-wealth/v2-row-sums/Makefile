# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_richest_customer_wealth: tests/test_richest_customer_wealth.c src/richest_customer_wealth.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/richest_customer_wealth.c tests/test_richest_customer_wealth.c -lm -o $@

.PHONY: test clean
test: build/test_richest_customer_wealth
	./build/test_richest_customer_wealth

clean:
	rm -rf build
