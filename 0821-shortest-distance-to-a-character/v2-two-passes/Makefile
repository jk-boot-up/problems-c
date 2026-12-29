# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_distance_to_character: tests/test_distance_to_character.c src/distance_to_character.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/distance_to_character.c tests/test_distance_to_character.c -lm -o $@

.PHONY: test clean
test: build/test_distance_to_character
	./build/test_distance_to_character

clean:
	rm -rf build
