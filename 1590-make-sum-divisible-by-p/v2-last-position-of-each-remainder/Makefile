# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sum_divisible_by_p: tests/test_sum_divisible_by_p.c src/sum_divisible_by_p.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sum_divisible_by_p.c tests/test_sum_divisible_by_p.c -lm -o $@

.PHONY: test clean
test: build/test_sum_divisible_by_p
	./build/test_sum_divisible_by_p

clean:
	rm -rf build
