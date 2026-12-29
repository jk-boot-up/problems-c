# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_unique_bs_ts: tests/test_unique_bs_ts.c src/unique_bs_ts.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/unique_bs_ts.c tests/test_unique_bs_ts.c -lm -o $@

.PHONY: test clean
test: build/test_unique_bs_ts
	./build/test_unique_bs_ts

clean:
	rm -rf build
