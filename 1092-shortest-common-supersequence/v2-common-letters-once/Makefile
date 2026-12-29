# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_shortest_supersequence: tests/test_shortest_supersequence.c src/shortest_supersequence.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/shortest_supersequence.c tests/test_shortest_supersequence.c -lm -o $@

.PHONY: test clean
test: build/test_shortest_supersequence
	./build/test_shortest_supersequence

clean:
	rm -rf build
