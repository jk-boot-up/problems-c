# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_game_of_life: tests/test_game_of_life.c src/game_of_life.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/game_of_life.c tests/test_game_of_life.c -lm -o $@

.PHONY: test clean
test: build/test_game_of_life
	./build/test_game_of_life

clean:
	rm -rf build
