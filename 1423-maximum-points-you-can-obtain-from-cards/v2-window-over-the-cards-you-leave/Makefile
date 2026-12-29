# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_max_points_from_cards: tests/test_max_points_from_cards.c src/max_points_from_cards.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/max_points_from_cards.c tests/test_max_points_from_cards.c -lm -o $@

.PHONY: test clean
test: build/test_max_points_from_cards
	./build/test_max_points_from_cards

clean:
	rm -rf build
