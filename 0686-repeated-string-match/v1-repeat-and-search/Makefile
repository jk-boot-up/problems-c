# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_repeated_string_match: tests/test_repeated_string_match.c src/repeated_string_match.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/repeated_string_match.c tests/test_repeated_string_match.c -lm -o $@

.PHONY: test clean
test: build/test_repeated_string_match
	./build/test_repeated_string_match

clean:
	rm -rf build
