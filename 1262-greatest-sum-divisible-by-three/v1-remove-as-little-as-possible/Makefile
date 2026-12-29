# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_greatest_sum_divisible_by_three: tests/test_greatest_sum_divisible_by_three.c src/greatest_sum_divisible_by_three.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/greatest_sum_divisible_by_three.c tests/test_greatest_sum_divisible_by_three.c -lm -o $@

.PHONY: test clean
test: build/test_greatest_sum_divisible_by_three
	./build/test_greatest_sum_divisible_by_three

clean:
	rm -rf build
