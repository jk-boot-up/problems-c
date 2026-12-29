# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_fixed_bound_subarrays: tests/test_fixed_bound_subarrays.c src/fixed_bound_subarrays.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/fixed_bound_subarrays.c tests/test_fixed_bound_subarrays.c -lm -o $@

.PHONY: test clean
test: build/test_fixed_bound_subarrays
	./build/test_fixed_bound_subarrays

clean:
	rm -rf build
