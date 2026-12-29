# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_first_unique_character: tests/test_first_unique_character.c src/first_unique_character.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/first_unique_character.c tests/test_first_unique_character.c -lm -o $@

.PHONY: test clean
test: build/test_first_unique_character
	./build/test_first_unique_character

clean:
	rm -rf build
