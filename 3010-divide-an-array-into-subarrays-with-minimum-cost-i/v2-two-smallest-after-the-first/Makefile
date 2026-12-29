# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_three_parts_minimum_cost: tests/test_three_parts_minimum_cost.c src/three_parts_minimum_cost.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/three_parts_minimum_cost.c tests/test_three_parts_minimum_cost.c -lm -o $@

.PHONY: test clean
test: build/test_three_parts_minimum_cost
	./build/test_three_parts_minimum_cost

clean:
	rm -rf build
