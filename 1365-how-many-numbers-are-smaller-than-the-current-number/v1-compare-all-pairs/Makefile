# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_smaller_than_current: tests/test_smaller_than_current.c src/smaller_than_current.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/smaller_than_current.c tests/test_smaller_than_current.c -lm -o $@

.PHONY: test clean
test: build/test_smaller_than_current
	./build/test_smaller_than_current

clean:
	rm -rf build
