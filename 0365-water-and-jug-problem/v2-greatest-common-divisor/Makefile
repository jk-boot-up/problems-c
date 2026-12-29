# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_water_and_jug: tests/test_water_and_jug.c src/water_and_jug.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/water_and_jug.c tests/test_water_and_jug.c -lm -o $@

.PHONY: test clean
test: build/test_water_and_jug
	./build/test_water_and_jug

clean:
	rm -rf build
