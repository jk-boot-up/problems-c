# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_missing_and_repeated: tests/test_missing_and_repeated.c src/missing_and_repeated.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/missing_and_repeated.c tests/test_missing_and_repeated.c -lm -o $@

.PHONY: test clean
test: build/test_missing_and_repeated
	./build/test_missing_and_repeated

clean:
	rm -rf build
