# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_pacific_atlantic_water_flow: tests/test_pacific_atlantic_water_flow.c src/pacific_atlantic_water_flow.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/pacific_atlantic_water_flow.c tests/test_pacific_atlantic_water_flow.c -lm -o $@

.PHONY: test clean
test: build/test_pacific_atlantic_water_flow
	./build/test_pacific_atlantic_water_flow

clean:
	rm -rf build
