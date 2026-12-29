# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_minimum_start_value: tests/test_minimum_start_value.c src/minimum_start_value.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/minimum_start_value.c tests/test_minimum_start_value.c -lm -o $@

.PHONY: test clean
test: build/test_minimum_start_value
	./build/test_minimum_start_value

clean:
	rm -rf build
