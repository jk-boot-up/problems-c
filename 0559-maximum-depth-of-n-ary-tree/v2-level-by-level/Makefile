# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_nary_max_depth: tests/test_nary_max_depth.c src/nary_max_depth.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/nary_max_depth.c tests/test_nary_max_depth.c -lm -o $@

.PHONY: test clean
test: build/test_nary_max_depth
	./build/test_nary_max_depth

clean:
	rm -rf build
