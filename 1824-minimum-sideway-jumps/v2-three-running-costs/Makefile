# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_min_sideway_jumps: tests/test_min_sideway_jumps.c src/min_sideway_jumps.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/min_sideway_jumps.c tests/test_min_sideway_jumps.c -lm -o $@

.PHONY: test clean
test: build/test_min_sideway_jumps
	./build/test_min_sideway_jumps

clean:
	rm -rf build
