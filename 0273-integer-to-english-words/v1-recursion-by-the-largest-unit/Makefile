# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_integer_to_english: tests/test_integer_to_english.c src/integer_to_english.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/integer_to_english.c tests/test_integer_to_english.c -lm -o $@

.PHONY: test clean
test: build/test_integer_to_english
	./build/test_integer_to_english

clean:
	rm -rf build
