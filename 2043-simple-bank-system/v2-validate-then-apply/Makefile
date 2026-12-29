# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_simple_bank_system: tests/test_simple_bank_system.c src/simple_bank_system.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/simple_bank_system.c tests/test_simple_bank_system.c -lm -o $@

.PHONY: test clean
test: build/test_simple_bank_system
	./build/test_simple_bank_system

clean:
	rm -rf build
