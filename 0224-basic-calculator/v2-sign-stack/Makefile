# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_basic_calculator: tests/test_basic_calculator.c src/basic_calculator.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/basic_calculator.c tests/test_basic_calculator.c -lm -o $@

.PHONY: test clean
test: build/test_basic_calculator
	./build/test_basic_calculator

clean:
	rm -rf build
