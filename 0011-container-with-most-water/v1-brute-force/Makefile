# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_container_with_most_water: tests/test_container_with_most_water.c src/container_with_most_water.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/container_with_most_water.c tests/test_container_with_most_water.c -lm -o $@

.PHONY: test clean
test: build/test_container_with_most_water
	./build/test_container_with_most_water

clean:
	rm -rf build
