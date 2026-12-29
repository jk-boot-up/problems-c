# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_area_covering_ones: tests/test_area_covering_ones.c src/area_covering_ones.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/area_covering_ones.c tests/test_area_covering_ones.c -lm -o $@

.PHONY: test clean
test: build/test_area_covering_ones
	./build/test_area_covering_ones

clean:
	rm -rf build
