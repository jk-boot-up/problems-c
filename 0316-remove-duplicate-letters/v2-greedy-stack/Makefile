# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_remove_duplicate_letters: tests/test_remove_duplicate_letters.c src/remove_duplicate_letters.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/remove_duplicate_letters.c tests/test_remove_duplicate_letters.c -lm -o $@

.PHONY: test clean
test: build/test_remove_duplicate_letters
	./build/test_remove_duplicate_letters

clean:
	rm -rf build
