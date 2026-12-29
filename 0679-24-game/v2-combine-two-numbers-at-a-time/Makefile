# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_twenty_four_game: tests/test_twenty_four_game.c src/twenty_four_game.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/twenty_four_game.c tests/test_twenty_four_game.c -lm -o $@

.PHONY: test clean
test: build/test_twenty_four_game
	./build/test_twenty_four_game

clean:
	rm -rf build
