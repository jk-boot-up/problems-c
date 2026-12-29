# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_group_anagrams: tests/test_group_anagrams.c src/group_anagrams.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/group_anagrams.c tests/test_group_anagrams.c -lm -o $@

.PHONY: test clean
test: build/test_group_anagrams
	./build/test_group_anagrams

clean:
	rm -rf build
