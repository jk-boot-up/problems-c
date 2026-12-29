# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_sum_of_distances: tests/test_sum_of_distances.c src/sum_of_distances.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/sum_of_distances.c tests/test_sum_of_distances.c -lm -o $@

.PHONY: test clean
test: build/test_sum_of_distances
	./build/test_sum_of_distances

clean:
	rm -rf build
