# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_avoid_flood: tests/test_avoid_flood.c src/avoid_flood.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/avoid_flood.c tests/test_avoid_flood.c -lm -o $@

.PHONY: test clean
test: build/test_avoid_flood
	./build/test_avoid_flood

clean:
	rm -rf build
