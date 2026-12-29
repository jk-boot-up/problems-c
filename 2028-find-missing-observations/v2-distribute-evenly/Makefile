# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_missing_rolls: tests/test_missing_rolls.c src/missing_rolls.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/missing_rolls.c tests/test_missing_rolls.c -lm -o $@

.PHONY: test clean
test: build/test_missing_rolls
	./build/test_missing_rolls

clean:
	rm -rf build
