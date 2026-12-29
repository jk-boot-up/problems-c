# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_keys_and_rooms: tests/test_keys_and_rooms.c src/keys_and_rooms.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/keys_and_rooms.c tests/test_keys_and_rooms.c -lm -o $@

.PHONY: test clean
test: build/test_keys_and_rooms
	./build/test_keys_and_rooms

clean:
	rm -rf build
