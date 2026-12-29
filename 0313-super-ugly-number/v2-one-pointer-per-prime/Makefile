# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_super_ugly_number: tests/test_super_ugly_number.c src/super_ugly_number.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/super_ugly_number.c tests/test_super_ugly_number.c -lm -o $@

.PHONY: test clean
test: build/test_super_ugly_number
	./build/test_super_ugly_number

clean:
	rm -rf build
