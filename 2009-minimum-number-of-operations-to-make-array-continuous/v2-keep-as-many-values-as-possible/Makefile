# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_make_array_continuous: tests/test_make_array_continuous.c src/make_array_continuous.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/make_array_continuous.c tests/test_make_array_continuous.c -lm -o $@

.PHONY: test clean
test: build/test_make_array_continuous
	./build/test_make_array_continuous

clean:
	rm -rf build
