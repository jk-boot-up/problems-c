# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_invalid_transactions: tests/test_invalid_transactions.c src/invalid_transactions.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/invalid_transactions.c tests/test_invalid_transactions.c -lm -o $@

.PHONY: test clean
test: build/test_invalid_transactions
	./build/test_invalid_transactions

clean:
	rm -rf build
