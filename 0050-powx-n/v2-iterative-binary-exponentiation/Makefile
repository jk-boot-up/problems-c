# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_pow_xn: tests/test_pow_xn.c src/pow_xn.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/pow_xn.c tests/test_pow_xn.c -lm -o $@

.PHONY: test clean
test: build/test_pow_xn
	./build/test_pow_xn

clean:
	rm -rf build
