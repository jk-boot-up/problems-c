# make test   build and run the tests with the address and undefined-behaviour sanitizers
# make clean  remove the build folder
CC ?= cc
CFLAGS ?= -g -O1
SANITIZE ?= -fsanitize=address,undefined -fno-sanitize-recover=all
override CFLAGS += -std=c11 -D_XOPEN_SOURCE=700 -Wall -Wextra -Werror -Isrc

build/test_k_weakest_rows: tests/test_k_weakest_rows.c src/k_weakest_rows.c $(wildcard src/*.h tests/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) $(SANITIZE) -include tests/mem_check.h src/k_weakest_rows.c tests/test_k_weakest_rows.c -lm -o $@

.PHONY: test clean
test: build/test_k_weakest_rows
	./build/test_k_weakest_rows

clean:
	rm -rf build
