# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_find_the_town_judge: tests/test_find_the_town_judge.c src/find_the_town_judge.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/find_the_town_judge.c tests/test_find_the_town_judge.c -lm -o $@

.PHONY: test clean
test: build/test_find_the_town_judge
	./build/test_find_the_town_judge

clean:
	rm -rf build
