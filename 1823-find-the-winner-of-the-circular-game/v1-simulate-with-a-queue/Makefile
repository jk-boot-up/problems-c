# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_circular_game_winner: tests/test_circular_game_winner.c src/circular_game_winner.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/circular_game_winner.c tests/test_circular_game_winner.c -lm -o $@

.PHONY: test clean
test: build/test_circular_game_winner
	./build/test_circular_game_winner

clean:
	rm -rf build
