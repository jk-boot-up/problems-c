# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_put_marbles_in_bags: tests/test_put_marbles_in_bags.c src/put_marbles_in_bags.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/put_marbles_in_bags.c tests/test_put_marbles_in_bags.c -lm -o $@

.PHONY: test clean
test: build/test_put_marbles_in_bags
	./build/test_put_marbles_in_bags

clean:
	rm -rf build
