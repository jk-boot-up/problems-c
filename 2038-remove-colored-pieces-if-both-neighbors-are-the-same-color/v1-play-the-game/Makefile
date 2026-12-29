# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_colored_pieces: tests/test_colored_pieces.c src/colored_pieces.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/colored_pieces.c tests/test_colored_pieces.c -lm -o $@

.PHONY: test clean
test: build/test_colored_pieces
	./build/test_colored_pieces

clean:
	rm -rf build
