# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_three_sum_closest: tests/test_three_sum_closest.c src/three_sum_closest.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/three_sum_closest.c tests/test_three_sum_closest.c -lm -o $@

.PHONY: test clean
test: build/test_three_sum_closest
	./build/test_three_sum_closest

clean:
	rm -rf build
