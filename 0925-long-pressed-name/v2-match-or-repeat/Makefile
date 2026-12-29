# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_long_pressed_name: tests/test_long_pressed_name.c src/long_pressed_name.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/long_pressed_name.c tests/test_long_pressed_name.c -lm -o $@

.PHONY: test clean
test: build/test_long_pressed_name
	./build/test_long_pressed_name

clean:
	rm -rf build
