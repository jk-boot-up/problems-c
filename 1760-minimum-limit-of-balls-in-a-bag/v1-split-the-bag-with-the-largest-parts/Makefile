# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_minimum_bag_limit: tests/test_minimum_bag_limit.c src/minimum_bag_limit.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/minimum_bag_limit.c tests/test_minimum_bag_limit.c -lm -o $@

.PHONY: test clean
test: build/test_minimum_bag_limit
	./build/test_minimum_bag_limit

clean:
	rm -rf build
