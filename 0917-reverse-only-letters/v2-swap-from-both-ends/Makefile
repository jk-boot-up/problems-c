# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_reverse_only_letters: tests/test_reverse_only_letters.c src/reverse_only_letters.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/reverse_only_letters.c tests/test_reverse_only_letters.c -lm -o $@

.PHONY: test clean
test: build/test_reverse_only_letters
	./build/test_reverse_only_letters

clean:
	rm -rf build
