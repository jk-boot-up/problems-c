# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_asteroid_collision: tests/test_asteroid_collision.c src/asteroid_collision.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/asteroid_collision.c tests/test_asteroid_collision.c -lm -o $@

.PHONY: test clean
test: build/test_asteroid_collision
	./build/test_asteroid_collision

clean:
	rm -rf build
