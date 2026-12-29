# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_hills_and_valleys: tests/test_hills_and_valleys.c src/hills_and_valleys.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/hills_and_valleys.c tests/test_hills_and_valleys.c -lm -o $@

.PHONY: test clean
test: build/test_hills_and_valleys
	./build/test_hills_and_valleys

clean:
	rm -rf build
