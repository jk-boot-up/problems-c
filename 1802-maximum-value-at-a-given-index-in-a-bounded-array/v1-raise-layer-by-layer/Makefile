# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_bounded_array_maximum: tests/test_bounded_array_maximum.c src/bounded_array_maximum.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/bounded_array_maximum.c tests/test_bounded_array_maximum.c -lm -o $@

.PHONY: test clean
test: build/test_bounded_array_maximum
	./build/test_bounded_array_maximum

clean:
	rm -rf build
