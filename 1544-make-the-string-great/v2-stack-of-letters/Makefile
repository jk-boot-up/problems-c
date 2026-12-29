# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_make_string_great: tests/test_make_string_great.c src/make_string_great.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/make_string_great.c tests/test_make_string_great.c -lm -o $@

.PHONY: test clean
test: build/test_make_string_great
	./build/test_make_string_great

clean:
	rm -rf build
