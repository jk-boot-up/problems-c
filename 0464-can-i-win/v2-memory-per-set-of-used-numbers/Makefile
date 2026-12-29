# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_can_i_win: tests/test_can_i_win.c src/can_i_win.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/can_i_win.c tests/test_can_i_win.c -lm -o $@

.PHONY: test clean
test: build/test_can_i_win
	./build/test_can_i_win

clean:
	rm -rf build
