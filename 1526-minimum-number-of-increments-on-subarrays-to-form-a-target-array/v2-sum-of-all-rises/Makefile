# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_min_increments_on_subarrays: tests/test_min_increments_on_subarrays.c src/min_increments_on_subarrays.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/min_increments_on_subarrays.c tests/test_min_increments_on_subarrays.c -lm -o $@

.PHONY: test clean
test: build/test_min_increments_on_subarrays
	./build/test_min_increments_on_subarrays

clean:
	rm -rf build
