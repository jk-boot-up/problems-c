# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_one_bit_character: tests/test_one_bit_character.c src/one_bit_character.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/one_bit_character.c tests/test_one_bit_character.c -lm -o $@

.PHONY: test clean
test: build/test_one_bit_character
	./build/test_one_bit_character

clean:
	rm -rf build
