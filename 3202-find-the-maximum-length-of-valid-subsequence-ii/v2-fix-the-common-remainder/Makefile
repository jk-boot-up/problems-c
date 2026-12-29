# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_valid_subsequence_two: tests/test_valid_subsequence_two.c src/valid_subsequence_two.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/valid_subsequence_two.c tests/test_valid_subsequence_two.c -lm -o $@

.PHONY: test clean
test: build/test_valid_subsequence_two
	./build/test_valid_subsequence_two

clean:
	rm -rf build
