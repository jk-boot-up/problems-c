# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_as_far_from_land: tests/test_as_far_from_land.c src/as_far_from_land.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/as_far_from_land.c tests/test_as_far_from_land.c -lm -o $@

.PHONY: test clean
test: build/test_as_far_from_land
	./build/test_as_far_from_land

clean:
	rm -rf build
