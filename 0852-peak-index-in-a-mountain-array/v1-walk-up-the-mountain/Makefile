# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_peak_index_in_mountain: tests/test_peak_index_in_mountain.c src/peak_index_in_mountain.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/peak_index_in_mountain.c tests/test_peak_index_in_mountain.c -lm -o $@

.PHONY: test clean
test: build/test_peak_index_in_mountain
	./build/test_peak_index_in_mountain

clean:
	rm -rf build
