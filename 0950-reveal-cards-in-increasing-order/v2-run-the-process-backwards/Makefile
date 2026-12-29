# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_reveal_cards_increasing: tests/test_reveal_cards_increasing.c src/reveal_cards_increasing.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/reveal_cards_increasing.c tests/test_reveal_cards_increasing.c -lm -o $@

.PHONY: test clean
test: build/test_reveal_cards_increasing
	./build/test_reveal_cards_increasing

clean:
	rm -rf build
