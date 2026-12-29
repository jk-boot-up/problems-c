# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_counting_bits: tests/test_counting_bits.c src/counting_bits.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/counting_bits.c tests/test_counting_bits.c -lm -o $@

.PHONY: test clean
test: build/test_counting_bits
	./build/test_counting_bits

clean:
	rm -rf build
