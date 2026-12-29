# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_hamster_food_buckets: tests/test_hamster_food_buckets.c src/hamster_food_buckets.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/hamster_food_buckets.c tests/test_hamster_food_buckets.c -lm -o $@

.PHONY: test clean
test: build/test_hamster_food_buckets
	./build/test_hamster_food_buckets

clean:
	rm -rf build
