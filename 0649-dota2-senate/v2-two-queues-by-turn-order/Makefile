# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_dota2_senate: tests/test_dota2_senate.c src/dota2_senate.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/dota2_senate.c tests/test_dota2_senate.c -lm -o $@

.PHONY: test clean
test: build/test_dota2_senate
	./build/test_dota2_senate

clean:
	rm -rf build
