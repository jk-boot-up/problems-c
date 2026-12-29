# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_two_keys_keyboard: tests/test_two_keys_keyboard.c src/two_keys_keyboard.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/two_keys_keyboard.c tests/test_two_keys_keyboard.c -lm -o $@

.PHONY: test clean
test: build/test_two_keys_keyboard
	./build/test_two_keys_keyboard

clean:
	rm -rf build
