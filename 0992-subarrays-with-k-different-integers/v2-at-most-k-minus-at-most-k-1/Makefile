# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_subarrays_k_distinct: tests/test_subarrays_k_distinct.c src/subarrays_k_distinct.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/subarrays_k_distinct.c tests/test_subarrays_k_distinct.c -lm -o $@

.PHONY: test clean
test: build/test_subarrays_k_distinct
	./build/test_subarrays_k_distinct

clean:
	rm -rf build
