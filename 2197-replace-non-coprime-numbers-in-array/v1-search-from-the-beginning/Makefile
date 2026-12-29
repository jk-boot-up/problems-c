# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_replace_non_coprimes: tests/test_replace_non_coprimes.c src/replace_non_coprimes.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/replace_non_coprimes.c tests/test_replace_non_coprimes.c -lm -o $@

.PHONY: test clean
test: build/test_replace_non_coprimes
	./build/test_replace_non_coprimes

clean:
	rm -rf build
