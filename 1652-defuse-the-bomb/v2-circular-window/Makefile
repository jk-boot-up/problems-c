# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_defuse_the_bomb: tests/test_defuse_the_bomb.c src/defuse_the_bomb.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/defuse_the_bomb.c tests/test_defuse_the_bomb.c -lm -o $@

.PHONY: test clean
test: build/test_defuse_the_bomb
	./build/test_defuse_the_bomb

clean:
	rm -rf build
