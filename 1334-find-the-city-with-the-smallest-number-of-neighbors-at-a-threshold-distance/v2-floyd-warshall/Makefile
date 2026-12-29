# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_city_with_fewest_neighbors: tests/test_city_with_fewest_neighbors.c src/city_with_fewest_neighbors.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/city_with_fewest_neighbors.c tests/test_city_with_fewest_neighbors.c -lm -o $@

.PHONY: test clean
test: build/test_city_with_fewest_neighbors
	./build/test_city_with_fewest_neighbors

clean:
	rm -rf build
