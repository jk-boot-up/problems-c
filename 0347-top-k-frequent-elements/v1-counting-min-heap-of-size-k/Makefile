# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_top_k_frequent: tests/test_top_k_frequent.c src/top_k_frequent.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/top_k_frequent.c tests/test_top_k_frequent.c -lm -o $@

.PHONY: test clean
test: build/test_top_k_frequent
	./build/test_top_k_frequent

clean:
	rm -rf build
