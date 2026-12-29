# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_maximal_rectangle: tests/test_maximal_rectangle.c src/maximal_rectangle.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/maximal_rectangle.c tests/test_maximal_rectangle.c -lm -o $@

.PHONY: test clean
test: build/test_maximal_rectangle
	./build/test_maximal_rectangle

clean:
	rm -rf build
