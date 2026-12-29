# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_unique_frequencies: tests/test_unique_frequencies.c src/unique_frequencies.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/unique_frequencies.c tests/test_unique_frequencies.c -lm -o $@

.PHONY: test clean
test: build/test_unique_frequencies
	./build/test_unique_frequencies

clean:
	rm -rf build
