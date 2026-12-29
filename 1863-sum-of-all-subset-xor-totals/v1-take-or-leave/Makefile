# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_subset_xor_totals: tests/test_subset_xor_totals.c src/subset_xor_totals.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/subset_xor_totals.c tests/test_subset_xor_totals.c -lm -o $@

.PHONY: test clean
test: build/test_subset_xor_totals
	./build/test_subset_xor_totals

clean:
	rm -rf build
