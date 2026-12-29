# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_first_and_last_position: tests/test_first_and_last_position.c src/first_and_last_position.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/first_and_last_position.c tests/test_first_and_last_position.c -lm -o $@

.PHONY: test clean
test: build/test_first_and_last_position
	./build/test_first_and_last_position

clean:
	rm -rf build
