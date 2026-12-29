# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_stone_game_three: tests/test_stone_game_three.c src/stone_game_three.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/stone_game_three.c tests/test_stone_game_three.c -lm -o $@

.PHONY: test clean
test: build/test_stone_game_three
	./build/test_stone_game_three

clean:
	rm -rf build
