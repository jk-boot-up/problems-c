# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_letter_combinations: tests/test_letter_combinations.c src/letter_combinations.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/letter_combinations.c tests/test_letter_combinations.c -lm -o $@

.PHONY: test clean
test: build/test_letter_combinations
	./build/test_letter_combinations

clean:
	rm -rf build
