# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_min_cost_to_equalize: tests/test_min_cost_to_equalize.c src/min_cost_to_equalize.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/min_cost_to_equalize.c tests/test_min_cost_to_equalize.c -lm -o $@

.PHONY: test clean
test: build/test_min_cost_to_equalize
	./build/test_min_cost_to_equalize

clean:
	rm -rf build
