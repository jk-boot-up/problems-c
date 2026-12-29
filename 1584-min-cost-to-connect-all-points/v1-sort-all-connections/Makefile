# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_min_cost_connect_points: tests/test_min_cost_connect_points.c src/min_cost_connect_points.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/min_cost_connect_points.c tests/test_min_cost_connect_points.c -lm -o $@

.PHONY: test clean
test: build/test_min_cost_connect_points
	./build/test_min_cost_connect_points

clean:
	rm -rf build
